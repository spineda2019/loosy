use chrono::{Datelike, Timelike};

slint::include_modules!();

#[derive(Debug)]
enum AppError {
    SlintPlatform(slint::PlatformError),
    SlintEventLoop(slint::EventLoopError),
    Join(tokio::task::JoinError),
    TaskChannel(std::sync::mpsc::SendError<TaskMessage>),
}

impl std::fmt::Display for AppError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            Self::SlintPlatform(pe) => write!(f, "AppError::SlintPlatform({})", pe),
            Self::SlintEventLoop(ele) => ele.fmt(f),
            Self::Join(j) => j.fmt(f),
            Self::TaskChannel(t) => write!(f, "Self::TaskChannel({})", t),
        }
    }
}

type Res = Result<(), AppError>;

enum TaskMessage {
    Message(libcomm::Message),
    ConnectionFailure(String),
    Shutdown,
}

#[tokio::main]
async fn main() -> Result<(), AppError> {
    const {
        assert!(cfg!(target_os = "ios"), "loosy_ios must be built for iOS");
    }

    let (tx, rx) = std::sync::mpsc::channel();

    let (comm_result, ui_result) = tokio::join!(
        tokio::spawn(comm("127.0.0.1:42420", tx)), // prevent blocking from UI
        ui(rx)                                     // Runs on main thread
    );
    let comm_result = comm_result.map_err(AppError::Join)?;

    ui_result?;
    comm_result
}

async fn comm(address: &str, tx: std::sync::mpsc::Sender<TaskMessage>) -> Res {
    type Tx = std::sync::mpsc::Sender<TaskMessage>;
    type CreateRet = Result<libcomm::tcp::LoosyClient, AppError>;
    async fn create_client(address: &str, tx: Tx) -> CreateRet {
        loop {
            match libcomm::tcp::LoosyClient::new_async(address).await {
                Ok(client) => break Ok(client),
                Err(e) => {
                    tx.send(TaskMessage::ConnectionFailure(format!(
                        "Failed to connect to {}. Error: {}",
                        address, e
                    )))
                    .map_err(AppError::TaskChannel)?;
                    tokio::time::sleep(std::time::Duration::from_secs(1)).await;
                }
            }
        }
    }

    type ReadRet = Result<(), AppError>;
    async fn read_messages(mut client: libcomm::tcp::LoosyClient, tx: Tx) -> ReadRet {
        let mut fail_amount: u8 = 0;
        while fail_amount < 10 {
            if let Ok(m) = client.read_message_async().await {
                tx.send(TaskMessage::Message(m))
                    .map_err(AppError::TaskChannel)?;
            } else {
                fail_amount += 1;
            }
        }

        Ok(())
    }

    loop {
        let client = match create_client(address, tx.clone()).await {
            Ok(c) => c,
            Err(e) => {
                tx.send(TaskMessage::Shutdown)
                    .map_err(AppError::TaskChannel)?;
                return Err(e);
            }
        };
        if let Err(e) = read_messages(client, tx.clone()).await {
            tx.send(TaskMessage::Shutdown)
                .map_err(AppError::TaskChannel)?;
            return Err(e);
        }
    }
}

async fn ui(rx: std::sync::mpsc::Receiver<TaskMessage>) -> Res {
    let window: AppWindow = AppWindow::new().map_err(AppError::SlintPlatform)?;
    let weak_handle: slint::Weak<AppWindow> = window.as_weak();

    async fn pump_messages(
        rx: std::sync::mpsc::Receiver<TaskMessage>,
        handle: slint::Weak<AppWindow>,
    ) -> Res {
        for message in rx {
            handle
                .upgrade_in_event_loop(|aw| {
                    let today = chrono::Local::now();
                    aw.set_last_message_date(Date {
                        day: today.day() as i32,
                        month: today.month() as i32,
                        year: today.year(),
                    });
                    aw.set_last_message_time(Time {
                        hour: today.hour() as i32,
                        minute: today.minute() as i32,
                        second: today.second() as i32,
                    });
                    match message {
                        TaskMessage::Message(m) => match m {
                            libcomm::Message::Heartbeat => {
                                if !aw.get_is_dirty() {
                                    aw.set_server_status(slint::SharedString::from("Up"));
                                    aw.set_server_message(slint::SharedString::from("Heartbeat"));
                                }
                            }
                            libcomm::Message::EventNotification(ev) => {
                                aw.set_server_status(slint::SharedString::from("Up"));
                                match ev {
                                    libcomm::Event::LightThresholdExceeded => {
                                        if !aw.get_is_dirty() {
                                            aw.set_server_message(slint::SharedString::from(
                                                "Lights are on!",
                                            ));
                                        }

                                        aw.set_is_dirty(true);
                                    }
                                    libcomm::Event::LightClear => {
                                        if aw.get_is_dirty() {
                                            aw.set_server_message(slint::SharedString::from(
                                                "Lighst have been turned off.",
                                            ));
                                        }
                                        aw.set_is_dirty(false);
                                    }
                                };
                            }
                            libcomm::Message::ErrorNotification(er) => {
                                aw.set_server_status(slint::SharedString::from("Server Error"));
                                match er {
                                    libcomm::ServerError::SensorFault(Some(fault)) => {
                                        aw.set_server_message(slint::SharedString::from(fault))
                                    }

                                    libcomm::ServerError::SensorFault(None) => aw
                                        .set_server_message(slint::SharedString::from(
                                            "Unknown hdw fault",
                                        )),
                                };
                            }
                        },
                        TaskMessage::ConnectionFailure(diag) => {
                            aw.set_server_status(slint::SharedString::from("Connection failure"));
                            aw.set_server_message(diag.into());
                        }
                        TaskMessage::Shutdown => {
                            aw.set_server_status(slint::SharedString::from("Shutting down"));
                            aw.set_server_message(slint::SharedString::from("Shutting down"));
                        }
                    }
                })
                .map_err(AppError::SlintEventLoop)?;
        }

        Ok(())
    }

    let pump_task = tokio::spawn(pump_messages(rx, weak_handle));

    tokio::task::block_in_place(|| window.run().map_err(AppError::SlintPlatform))?;

    pump_task.await.map_err(AppError::Join)?
}
