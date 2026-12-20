slint::include_modules!();

#[derive(Debug)]
enum AppError {
    SlintPlatform(slint::PlatformError),
}

impl std::fmt::Display for AppError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            Self::SlintPlatform(pe) => write!(f, "AppError::SlintPlatform({})", pe),
        }
    }
}

fn main() -> Result<(), AppError> {
    const {
        assert!(cfg!(target_os = "ios"), "loosy_ios must be built for iOS");
    }
    let window: AppWindow = AppWindow::new().map_err(AppError::SlintPlatform)?;

    if let Err(e) = window.run().map_err(AppError::SlintPlatform) {
        println!("{}", e);
        return Err(e);
    }

    Ok(())
}
