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

fn main() -> Result<(), AppError> {
    let ret = main_work();

    if let Err(e) = &ret {
        println!("Exiting with error: {}", e);
    }

    ret
}

fn main_work() -> Result<(), AppError> {
    use clap::Parser;
    let args = Args::parse();

    println!("Launching headless client");

    let mut client = libcomm::tcp::LoosyClient::new(&args.address).map_err(AppError::Io)?;
    let _ = client.read_message().map_err(AppError::Message)?;

    Ok(())
}
