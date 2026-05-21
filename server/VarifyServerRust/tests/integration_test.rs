use testcontainers::{core::IntoContainerPort, runners::AsyncRunner, GenericImage};
use varify_server_rust::redis::RedisClient;

/// Integration test that spins up a real Redis container via testcontainers.
/// Requires Docker to be running.
#[tokio::test]
#[ignore = "requires Docker to be running"]
async fn test_redis_set_and_get() {
    let container = GenericImage::new("redis", "7-alpine")
        .with_exposed_port(6379.tcp())
        .start()
        .await
        .expect("Failed to start Redis container");

    let host_port = container
        .get_host_port_ipv4(6379)
        .await
        .expect("Failed to get Redis port");

    let url = format!("redis://127.0.0.1:{}", host_port);
    let mut client = RedisClient::new(&url)
        .await
        .expect("Failed to connect to Redis");

    // Test set and get
    client
        .set_code("test@example.com", "abc123", 300)
        .await
        .expect("Failed to set code");

    let code = client
        .get_code("test@example.com")
        .await
        .expect("Failed to get code");
    assert_eq!(code, Some("abc123".to_string()));

    // Test non-existent key
    let missing = client
        .get_code("nonexistent@example.com")
        .await
        .expect("Failed to get code");
    assert_eq!(missing, None);
}
