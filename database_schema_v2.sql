
CREATE DATABASE IF NOT EXISTS iot_monitoramento;
USE iot_monitoramento;

-- Tabela para dados dos sensores
CREATE TABLE IF NOT EXISTS sensor_data (
    id INT AUTO_INCREMENT PRIMARY KEY,
    sensor_type VARCHAR(50) NOT NULL,
    value DECIMAL(10, 2) NOT NULL,
    unit VARCHAR(10) NOT NULL,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- Tabela para dados climáticos da API
CREATE TABLE IF NOT EXISTS weather_data (
    id INT AUTO_INCREMENT PRIMARY KEY,
    city VARCHAR(100) NOT NULL,
    country VARCHAR(100) NOT NULL,
    description VARCHAR(255),
    temperature DECIMAL(5, 2),
    humidity DECIMAL(5, 2),
    pressure DECIMAL(10, 2),
    wind_speed DECIMAL(5, 2),
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- Tabela para logs de alertas críticos
CREATE TABLE IF NOT EXISTS alert_logs (
    id INT AUTO_INCREMENT PRIMARY KEY,
    alert_type VARCHAR(50) NOT NULL,
    message TEXT NOT NULL,
    value DECIMAL(10, 2),
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- Índices para otimização de busca por tempo
CREATE INDEX idx_sensor_time ON sensor_data(timestamp);
CREATE INDEX idx_alert_time ON alert_logs(timestamp);
