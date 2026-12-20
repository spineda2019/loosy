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
}

impl std::fmt::Display for AppError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            AppError::Io(e) => e.fmt(f),
            AppError::Message(m) => m.fmt(f),
        }
    }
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

    let mut client = libcomm::tcp::LoosyClient::new_async(&args.address)
        .await
        .map_err(AppError::Io)?;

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
