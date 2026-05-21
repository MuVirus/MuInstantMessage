use tokio::sync::Mutex;
use tonic::{Request, Response, Status};

use crate::email::EmailSender;
use crate::error_codes;
use crate::message::varify_service_server::VarifyService;
use crate::message::{GetVarifyReq, GetVarifyResp};
use crate::redis::RedisClient;

pub struct VarifyServiceImpl {
    redis: Mutex<RedisClient>,
    email: EmailSender,
}

impl VarifyServiceImpl {
    pub fn new(redis: RedisClient, email: EmailSender) -> Self {
        Self {
            redis: Mutex::new(redis),
            email,
        }
    }
}

#[tonic::async_trait]
impl VarifyService for VarifyServiceImpl {
    async fn get_varify_code(
        &self,
        request: Request<GetVarifyReq>,
    ) -> Result<Response<GetVarifyResp>, Status> {
        let req = request.into_inner();
        let email = req.email.clone();

        let mut redis = self.redis.lock().await;

        let existing = redis.get_code(&email).await;
        let code = match existing {
            Ok(Some(code)) => {
                // Code already exists in Redis, return it without sending new email
                code
            }
            Ok(None) => {
                let code = uuid::Uuid::new_v4().to_string();

                if let Err(e) = redis.set_code(&email, &code, 180).await {
                    tracing::error!("Redis set_code error: {}", e);
                    return Ok(Response::new(GetVarifyResp {
                        error: error_codes::REDIS_ERR,
                        email,
                        code: String::new(),
                    }));
                }

                // Release Redis lock before sending email
                drop(redis);

                if let Err(e) = self.email.send_verification_code(&email, &code).await {
                    tracing::error!("Email send error: {}", e);
                    return Ok(Response::new(GetVarifyResp {
                        error: error_codes::EXCEPTION,
                        email,
                        code: String::new(),
                    }));
                }

                code
            }
            Err(e) => {
                tracing::error!("Redis get_code error: {}", e);
                return Ok(Response::new(GetVarifyResp {
                    error: error_codes::REDIS_ERR,
                    email,
                    code: String::new(),
                }));
            }
        };

        Ok(Response::new(GetVarifyResp {
            error: error_codes::SUCCESS,
            email,
            code,
        }))
    }
}
