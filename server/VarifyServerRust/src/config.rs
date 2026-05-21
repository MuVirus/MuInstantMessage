#[derive(Clone, Debug)]
pub struct Config {
    pub redis_url: String,
    pub smtp_host: String,
    pub smtp_port: u16,
    pub smtp_user: String,
    pub smtp_pass: String,
    pub server_addr: String,
}

impl Config {
    pub fn from_env() -> Result<Self, String> {
        use std::env;
        let _ = dotenvy::dotenv();

        let redis_host = env::var("REDIS_HOST").unwrap_or_else(|_| "127.0.0.1".into());
        let redis_port = env::var("REDIS_PORT").unwrap_or_else(|_| "6379".into());
        let redis_password = env::var("REDIS_PASSWORD").unwrap_or_default();

        let redis_url = if redis_password.is_empty() {
            format!("redis://{}:{}", redis_host, redis_port)
        } else {
            format!("redis://:{}@{}:{}", redis_password, redis_host, redis_port)
        };

        let smtp_host = env::var("SMTP_HOST").unwrap_or_else(|_| "smtp.163.com".into());
        let smtp_port: u16 = env::var("SMTP_PORT")
            .unwrap_or_else(|_| "465".into())
            .parse()
            .map_err(|e| format!("SMTP_PORT: {}", e))?;
        let smtp_user = env::var("SMTP_USER").map_err(|_| "SMTP_USER is required".to_string())?;
        let smtp_pass = env::var("SMTP_PASS").map_err(|_| "SMTP_PASS is required".to_string())?;
        let server_addr = env::var("SERVER_ADDR").unwrap_or_else(|_| "0.0.0.0:50056".into());

        Ok(Config {
            redis_url,
            smtp_host,
            smtp_port,
            smtp_user,
            smtp_pass,
            server_addr,
        })
    }

    /// Build a Config with explicit values. Useful for testing.
    pub fn new(
        redis_url: &str,
        smtp_host: &str,
        smtp_port: u16,
        smtp_user: &str,
        smtp_pass: &str,
        server_addr: &str,
    ) -> Self {
        Config {
            redis_url: redis_url.to_string(),
            smtp_host: smtp_host.to_string(),
            smtp_port,
            smtp_user: smtp_user.to_string(),
            smtp_pass: smtp_pass.to_string(),
            server_addr: server_addr.to_string(),
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_config_new() {
        let config = Config::new(
            "redis://127.0.0.1:6379",
            "smtp.163.com",
            465,
            "test@test.com",
            "pass",
            "0.0.0.0:50056",
        );

        assert_eq!(config.redis_url, "redis://127.0.0.1:6379");
        assert_eq!(config.smtp_host, "smtp.163.com");
        assert_eq!(config.smtp_port, 465);
        assert_eq!(config.smtp_user, "test@test.com");
        assert_eq!(config.smtp_pass, "pass");
        assert_eq!(config.server_addr, "0.0.0.0:50056");
    }

    #[test]
    fn test_config_new_custom() {
        let config = Config::new(
            "redis://:secret@10.0.0.1:6380",
            "smtp.qq.com",
            587,
            "admin@qq.com",
            "secret123",
            "127.0.0.1:9999",
        );

        assert_eq!(config.redis_url, "redis://:secret@10.0.0.1:6380");
        assert_eq!(config.smtp_host, "smtp.qq.com");
        assert_eq!(config.smtp_port, 587);
        assert_eq!(config.server_addr, "127.0.0.1:9999");
    }
}
