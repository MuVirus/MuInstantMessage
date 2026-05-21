pub mod config;
pub mod email;
pub mod redis;
pub mod service;

pub mod message {
    tonic::include_proto!("message");
}

/// Error codes matching the original Bun.js server's Errors enum.
pub mod error_codes {
    pub const SUCCESS: i32 = 0;
    pub const REDIS_ERR: i32 = 1;
    pub const EXCEPTION: i32 = 2;
}
