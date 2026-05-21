use std::net::SocketAddr;

use tonic::transport::Server;

use varify_server_rust::config::Config;
use varify_server_rust::email::EmailSender;
use varify_server_rust::message::varify_service_server::VarifyServiceServer;
use varify_server_rust::redis::RedisClient;
use varify_server_rust::service::VarifyServiceImpl;

#[tokio::main]
async fn main() -> Result<(), Box<dyn std::error::Error>> {
    tracing_subscriber::fmt()
        .with_env_filter(tracing_subscriber::EnvFilter::from_default_env())
        .init();

    let config = Config::from_env()?;
    tracing::info!("Configuration loaded");

    let redis = RedisClient::new(&config.redis_url).await?;
    tracing::info!("Connected to Redis");

    let email = EmailSender::new(
        &config.smtp_host,
        config.smtp_port,
        &config.smtp_user,
        &config.smtp_pass,
    )?;
    tracing::info!("Email sender configured");

    let service = VarifyServiceImpl::new(redis, email);
    let addr: SocketAddr = config.server_addr.parse()?;

    tracing::info!("Starting gRPC server on {}", addr);

    Server::builder()
        .add_service(VarifyServiceServer::new(service))
        .serve_with_shutdown(addr, shutdown_signal())
        .await?;

    Ok(())
}

async fn shutdown_signal() {
    let ctrl_c = async {
        tokio::signal::ctrl_c()
            .await
            .expect("failed to install Ctrl+C handler");
    };

    #[cfg(unix)]
    let terminate = async {
        tokio::signal::unix::signal(tokio::signal::unix::SignalKind::terminate())
            .expect("failed to install signal handler")
            .recv()
            .await;
    };

    #[cfg(not(unix))]
    let terminate = std::future::pending::<()>();

    tokio::select! {
        _ = ctrl_c => {},
        _ = terminate => {},
    }

    tracing::info!("Shutting down gracefully...");
}
