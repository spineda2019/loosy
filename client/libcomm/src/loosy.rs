#[derive(Debug)]
pub enum Event {
    LightThresholdExceeded, // light levels have been high for a long time
    LightClear,             // light levels fell back down beloe threshold
}

impl std::convert::TryFrom<u8> for Event {
    type Error = ();

    fn try_from(value: u8) -> Result<Self, Self::Error> {
        match value {
            0 => Ok(Self::LightThresholdExceeded),
            1 => Ok(Self::LightClear),
            _ => Err(()),
        }
    }
}

#[derive(Debug)]
pub enum ServerError {
    SensorFault(Option<String>),
}

impl ServerError {
    fn try_from_parts(val: u8, diag: &[u8]) -> Result<Self, ()> {
        match val {
            0 => Ok(Self::SensorFault(match diag {
                [] => None,
                non_empty => match std::str::from_utf8(non_empty) {
                    Ok(st) => Some(st.to_owned()),
                    // TODO(SEP): Somehow make this a better return value
                    Err(_) => Some(String::new()),
                },
            })),
            _ => Err(()),
        }
    }
}

#[derive(Debug)]
pub enum Message {
    Heartbeat,
    EventNotification(Event),
    ErrorNotification(ServerError),
}

#[derive(Debug)]
pub enum NewMessageError {
    EmptyPayload,
    InvalidStatusEnum,
    InvalidEventEnum,
    InvalidErrorCode,
    UnusedDanglingPayload,
    MissingEvent,
    MissingErrorCode,
}

impl NewMessageError {
    fn to_str_lit(&self) -> &str {
        match self {
            NewMessageError::EmptyPayload => "NewMessageError::EmptyPayload",
            NewMessageError::InvalidStatusEnum => "NewMessageError::InvalidStatusEnum",
            NewMessageError::InvalidEventEnum => "NewMessageError::InvalidEventEnum",
            NewMessageError::InvalidErrorCode => "NewMessageError::InvalidErrorCode",
            NewMessageError::UnusedDanglingPayload => "NewMessageError::UnusedDanglingPayload",
            NewMessageError::MissingEvent => "NewMessageError::MissingEvent",
            NewMessageError::MissingErrorCode => "NewMessageError::MissingErrorCode",
        }
    }
}

impl std::fmt::Display for NewMessageError {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "{}", self.to_str_lit())
    }
}

enum PayloadStatus {
    Heartbeat,
    Event,
    ErrorPayload,
}

impl std::convert::TryFrom<u8> for PayloadStatus {
    type Error = ();

    fn try_from(value: u8) -> Result<Self, Self::Error> {
        match value {
            0 => Ok(Self::Heartbeat),
            1 => Ok(Self::Event),
            2 => Ok(Self::ErrorPayload),
            _ => Err(()),
        }
    }
}

impl Message {
    pub(crate) fn new(raw: &[u8]) -> Result<Message, NewMessageError> {
        match raw {
            [] => Err(NewMessageError::EmptyPayload),
            [status, tail @ ..] => match PayloadStatus::try_from(*status) {
                Ok(PayloadStatus::Heartbeat) => match tail {
                    [] => Ok(Message::Heartbeat),
                    _ => Err(NewMessageError::UnusedDanglingPayload),
                },

                Ok(PayloadStatus::Event) => match tail {
                    [ev] => match Event::try_from(*ev) {
                        Ok(event) => Ok(Message::EventNotification(event)),
                        _ => Err(NewMessageError::InvalidEventEnum),
                    },
                    [] => Err(NewMessageError::MissingEvent),
                    _ => Err(NewMessageError::UnusedDanglingPayload),
                },

                Ok(PayloadStatus::ErrorPayload) => match tail {
                    [err_code, diag @ ..] => match ServerError::try_from_parts(*err_code, diag) {
                        Ok(server_error) => Ok(Message::ErrorNotification(server_error)),
                        Err(()) => Err(NewMessageError::InvalidErrorCode),
                    },
                    [] => Err(NewMessageError::MissingErrorCode),
                },

                Err(()) => Err(NewMessageError::InvalidStatusEnum),
            },
        }
    }
}

#[cfg(test)]
mod tests {
    use std::assert_matches;

    use crate::loosy::Message;

    #[test]
    fn test_bad_header() {
        let empty: [u8; 0] = [];
        assert_matches!(Message::new(&empty), Err(_));
    }
}
