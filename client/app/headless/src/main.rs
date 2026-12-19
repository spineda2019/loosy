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
    println!("Launching headless client");

    let ret = main_work();

    if let Err(e) = &ret {
        println!("Exiting with error: {}", e);
    }

    ret
}

fn main_work() -> Result<(), AppError> {
    let mut client = libcomm::tcp::LoosyClient::new().map_err(AppError::Io)?;
    let _ = client.read_message().map_err(AppError::Message)?;

    Ok(())
}
