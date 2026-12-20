fn main() -> std::io::Result<()> {
    const {
        assert!(
            cfg!(target_os = "macos"),
            "It is highly likley this xcode generation will fail outside of MacOS"
        );
    }

    println!("Generating xcode project");

    let cargo_dir: std::path::PathBuf = env!("CARGO_MANIFEST_DIR").into();
    let workspace_root = cargo_dir.parent().expect("could not find workspace root");

    let mut xcodegen_proc = std::process::Command::new("xcodegen");
    let xcodegen_proc = xcodegen_proc
        .current_dir(workspace_root)
        .args(["-s", "app/ios/project.yml"]);

    match xcodegen_proc.output() {
        Ok(out) => {
            print!("{}", String::from_utf8(out.stdout).unwrap());
        }
        Err(err) => {
            eprintln!("xcodegen: {}", err);
            return Err(err);
        }
    }

    let mut args = std::env::args();
    if args.find(|arg| arg == "open").is_some() {
        println!("Launching xcode...");

        let mut open_proc = std::process::Command::new("open");
        open_proc
            .current_dir(workspace_root)
            .arg("app/ios/Loosy.xcodeproj")
            .stdin(std::process::Stdio::null())
            .stdout(std::process::Stdio::null())
            .stderr(std::process::Stdio::null())
            .spawn()
            .expect("could not open Loosy.xcodeproj")
            .wait()
            .expect("Could not complete xcodegen");
    }

    Ok(())
}
