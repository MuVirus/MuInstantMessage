use lettre::message::Mailbox;
use lettre::transport::smtp::authentication::Credentials;
use lettre::{AsyncTransport, Message};

#[derive(Clone)]
pub struct EmailSender {
    mailer: lettre::AsyncSmtpTransport<lettre::Tokio1Executor>,
    from: Mailbox,
}

impl EmailSender {
    pub fn new(host: &str, port: u16, user: &str, pass: &str) -> Result<Self, String> {
        let from: Mailbox = user
            .parse()
            .map_err(|e| format!("Invalid SMTP user: {}", e))?;

        let mailer = lettre::AsyncSmtpTransport::<lettre::Tokio1Executor>::relay(host)
            .map_err(|e| format!("Invalid SMTP host: {}", e))?
            .port(port)
            .credentials(Credentials::new(user.to_string(), pass.to_string()))
            .build();

        Ok(EmailSender { mailer, from })
    }

    pub async fn send_verification_code(&self, to: &str, code: &str) -> Result<(), String> {
        let to_mailbox: Mailbox = to
            .parse()
            .map_err(|e| format!("Invalid email address: {}", e))?;

        let email = Message::builder()
            .from(self.from.clone())
            .to(to_mailbox)
            .subject("Chat验证码")
            .body(format!("您的验证码为{}，请在三分钟内完成注册", code))
            .map_err(|e| format!("Failed to build email: {}", e))?;

        self.mailer
            .send(email)
            .await
            .map_err(|e| format!("Failed to send email: {}", e))?;

        Ok(())
    }
}
