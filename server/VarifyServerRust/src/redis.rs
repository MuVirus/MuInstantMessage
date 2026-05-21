use redis::aio::MultiplexedConnection;
use redis::{AsyncCommands, RedisResult};

#[derive(Clone)]
pub struct RedisClient {
    conn: MultiplexedConnection,
}

impl RedisClient {
    pub async fn new(url: &str) -> RedisResult<Self> {
        let client = redis::Client::open(url)?;
        let conn = client.get_multiplexed_async_connection().await?;
        Ok(RedisClient { conn })
    }

    pub async fn get_code(&mut self, email: &str) -> RedisResult<Option<String>> {
        self.conn.get(email).await
    }

    pub async fn set_code(&mut self, email: &str, code: &str, ttl_secs: i64) -> RedisResult<()> {
        self.conn.set::<_, _, ()>(email, code).await?;
        self.conn.expire::<_, ()>(email, ttl_secs).await?;
        Ok(())
    }
}
