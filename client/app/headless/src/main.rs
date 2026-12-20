/// Client app for the light sensor server
#[derive(clap::Parser, Debug)]
#[command(version, about, long_about = None)]
struct Args {
    /// Server address
    #[arg(short, long, default_value = "127.0.0.1:42420")]
    address: String,
}

#[derive(Debug)]
enum AppError {
    Join(tokio::task::JoinError),
    TaskChannel(std::sync::mpsc::SendError<TaskMessage>),
}

impl std::fmt::Display for AppError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            Self::Join(j) => j.fmt(f),
            Self::TaskChannel(t) => write!(f, "Self::TaskChannel({})", t),
        }
    }
}

enum TaskMessage {
    Message(libcomm::Message),
    ConnectionFailure(String),
    Shutdown,
}

type Res = Result<(), AppError>;

#[tokio::main]
async fn main() -> Res {
    let ret: Res = main_work().await;

    if let Err(e) = &ret {
        println!("Exiting with error: {}", e);
    } else {
        println!("Exiting...");
    }

    ret
}

async fn main_work() -> Res {
    use clap::Parser;
    let args = Args::parse();

    println!("Launching headless client");

    let (tx, rx) = std::sync::mpsc::channel();

    let comm_task = comm(&args.address, tx);
    let ui_task = ui(rx);

    let (comm_res, ui_res) = tokio::join!(comm_task, tokio::spawn(ui_task));
    let ui_res = ui_res.map_err(AppError::Join)?;

    comm_res?;
    ui_res
}

async fn comm(address: &str, tx: std::sync::mpsc::Sender<TaskMessage>) -> Res {
    println!("Launching client");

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
        let client = create_client(address, tx.clone()).await?;
        read_messages(client, tx.clone()).await?;
    }

    tx.send(TaskMessage::Shutdown)
        .map_err(AppError::TaskChannel)?;

    Ok(())
}

async fn ui(rx: std::sync::mpsc::Receiver<TaskMessage>) -> Res {
    println!("Launching receiver");
    for message in rx {
        match message {
            TaskMessage::Shutdown => println!("Shutting down..."),
            TaskMessage::ConnectionFailure(s) => println!("{}", s),
            TaskMessage::Message(m) => println!("{:?}", m),
        }
    }
    Ok(())
}
