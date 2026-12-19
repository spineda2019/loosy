enum Event {
    LightThresholdExceeded, // ; light levels have been high for a long time
    LightClear,             // light levels fell back down beloe threshold
}

enum Error {
    SensorFault(Option<String>),
}

enum Message {
    Heartbeat,
    EventNotification(Event),
    ErrorNotification(Error),
}

enum NewMessageError {
    EmptyPayload,
    InvalidStatusEnum,
    InvalidEventEnum,
    InvalidErrorCode,
    UnusedDanglingPayload,
    MissingEvent,
    MissingErrorCode,
}

impl Message {
    const STATUS_HEARTBEAT: u8 = 0;
    const STATUS_EVENT: u8 = 1;
    const STATUS_ERROR: u8 = 2;

    const EVENT_LIGHT_ON: u8 = 0;
    const EVENT_LIGHT_CLEAR: u8 = 1;

    const ERROR_SENSOR_FAULT: u8 = 0;

    fn new(raw: &[u8]) -> Result<Message, NewMessageError> {
        match raw {
            [] => Err(NewMessageError::EmptyPayload),
            [status, tail @ ..] => match (*status, tail) {
                (Self::STATUS_HEARTBEAT, []) => Ok(Message::Heartbeat),
                (Self::STATUS_HEARTBEAT, _) => Err(NewMessageError::UnusedDanglingPayload),

                (Self::STATUS_EVENT, []) => Err(NewMessageError::MissingEvent),
                (Self::STATUS_EVENT, [ev]) => match *ev {
                    Self::EVENT_LIGHT_ON => {
                        Ok(Message::EventNotification(Event::LightThresholdExceeded))
                    }
                    Self::EVENT_LIGHT_CLEAR => Ok(Message::EventNotification(Event::LightClear)),
                    _ => Err(NewMessageError::InvalidEventEnum),
                },
                (Self::STATUS_EVENT, _) => Err(NewMessageError::UnusedDanglingPayload),

                (Self::STATUS_ERROR, []) => Err(NewMessageError::MissingErrorCode),
                (Self::STATUS_ERROR, [err_code, diag @ ..]) => match *err_code {
                    Self::ERROR_SENSOR_FAULT => {
                        Ok(Message::ErrorNotification(Error::SensorFault(match diag {
                            [] => None,
                            non_empty => match std::str::from_utf8(non_empty) {
                                Ok(st) => Some(st.to_owned()),
                                Err(_) => Some(String::new()),
                            },
                        })))
                    }
                    _ => Err(NewMessageError::InvalidErrorCode),
                },
                (_, _) => Err(NewMessageError::InvalidStatusEnum),
            },
        }
    }
}
