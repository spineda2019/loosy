pub enum TcpStream {
    Std(std::net::TcpStream),
    Tokio(tokio::net::TcpStream),
}

pub struct LoosyClient {
    stream: TcpStream,
    // Yes, 65k on the stack is large, but is 10x smaller than the max. Keep
    // for fast reuse, put the object on the heap if you can't afforf 65k on
    // the stack
    buf: [u8; u16::MAX as usize],
}

#[derive(Debug)]
pub enum ReadError {
    Runtime,
    Network(std::io::Error),
    MessageCreation(crate::loosy::NewMessageError),
}

impl std::fmt::Display for ReadError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            ReadError::Network(e) => e.fmt(f),
            ReadError::MessageCreation(m) => m.fmt(f),
            ReadError::Runtime => write!(f, "ReadError::Runtime"),
        }
    }
}

impl LoosyClient {
    pub fn new(addr: &str) -> Result<Self, std::io::Error> {
        match std::net::TcpStream::connect(addr) {
            Ok(stream) => Ok(Self {
                stream: TcpStream::Std(stream),
                buf: [0u8; u16::MAX as usize],
            }),
            Err(err) => Err(err),
        }
    }

    pub async fn new_async(addr: &str) -> Result<Self, tokio::io::Error> {
        match tokio::net::TcpStream::connect(addr).await {
            Ok(stream) => Ok(Self {
                stream: TcpStream::Tokio(stream),
                buf: [0u8; u16::MAX as usize],
            }),
            Err(err) => Err(err),
        }
    }

    pub fn read_message(&mut self) -> Result<crate::loosy::Message, ReadError> {
        let mut len_buf: [u8; 2] = [0u8; 2];
        let stream: &mut std::net::TcpStream = match &mut self.stream {
            TcpStream::Std(s) => s,
            TcpStream::Tokio(_) => return Err(ReadError::Runtime),
        };
        {
            use std::io::Read;
            stream
                .read_exact(&mut len_buf)
                .map_err(ReadError::Network)?;
        }

        let len = usize::from(u16::from_be_bytes(len_buf));

        {
            use std::io::Read;
            stream
                .read_exact(&mut self.buf[..len])
                .map_err(ReadError::Network)?;
        }

        crate::loosy::Message::new(&self.buf[..len]).map_err(ReadError::MessageCreation)
    }

    pub async fn read_message_async(&mut self) -> Result<crate::loosy::Message, ReadError> {
        let mut len_buf: [u8; 2] = [0u8; 2];
        let stream: &mut tokio::net::TcpStream = match &mut self.stream {
            TcpStream::Tokio(t) => t,
            TcpStream::Std(_) => return Err(ReadError::Runtime),
        };
        {
            use tokio::io::AsyncReadExt;
            stream
                .read_exact(&mut len_buf)
                .await
                .map_err(ReadError::Network)?;
        }

        let len = usize::from(u16::from_be_bytes(len_buf));

        {
            use tokio::io::AsyncReadExt;
            stream
                .read_exact(&mut self.buf[..len])
                .await
                .map_err(ReadError::Network)?;
        }

        crate::loosy::Message::new(&self.buf[..len]).map_err(ReadError::MessageCreation)
    }
}
