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
    Io(std::io::Error),
    Message(libcomm::tcp::ReadError),
    Join(tokio::task::JoinError),
    TaskChannel(std::sync::mpsc::SendError<TaskMessage>),
}

impl std::fmt::Display for AppError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            Self::Io(e) => e.fmt(f),
            Self::Message(m) => m.fmt(f),
            Self::Join(j) => j.fmt(f),
            Self::TaskChannel(_) => write!(f, "Self::TaskChannel"),
        }
    }
}

enum TaskMessage {
    Message(libcomm::Message),
    ConnectionFailure(String),
    Shutdown,
}

#[tokio::main]
async fn main() -> Result<(), AppError> {
    let ret: Result<(), AppError> = main_work().await;

    if let Err(e) = &ret {
        println!("Exiting with error: {}", e);
    }

    ret
}

async fn main_work() -> Result<(), AppError> {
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

async fn comm(address: &str, tx: std::sync::mpsc::Sender<TaskMessage>) -> Result<(), AppError> {
    println!("Launching client");
    let _ = tx;
    let mut client = loop {
        match libcomm::tcp::LoosyClient::new_async(address).await {
            Ok(client) => break client,
            Err(e) => {
                tx.send(TaskMessage::ConnectionFailure(format!(
                    "Failed to connect to {}. Error: {}",
                    address, e
                )))
                .map_err(AppError::TaskChannel)?;
                tokio::time::sleep(std::time::Duration::from_secs(1)).await;
            }
        }
    };
    let mut fail_amount: u8 = 0;
    while fail_amount < 10 {
        if client
            .read_message_async()
            .await
            .map_err(AppError::Message)
            .is_err()
        {
            fail_amount += 1;
        }
    }

    Ok(())
}

async fn ui(rx: std::sync::mpsc::Receiver<TaskMessage>) -> Result<(), AppError> {
    println!("Launching receiver");
    for message in rx {
        match message {
            TaskMessage::Shutdown => break,
            TaskMessage::ConnectionFailure(s) => println!("{}", s),
            TaskMessage::Message(m) => println!("{:?}", m),
        }
    }
    Ok(())
}
