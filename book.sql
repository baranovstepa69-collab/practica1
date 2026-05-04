CREATE DATABASE BookCatalogDB;


USE BookCatalogDB;


CREATE TABLE Books (
    ID INT PRIMARY KEY auto_increment,
    Title NVARCHAR(255) NOT NULL,
    Author NVARCHAR(255) NOT NULL,
    Year INT,
    Price DECIMAL(10, 2),
    IsAvailable BIT
);


-- Добавляем тестовые данные
INSERT INTO Books (Title, Author, Year, Price, IsAvailable) VALUES
('Война и мир', 'Лев Толстой', 1869, 500.00, 1),
('Преступление и наказание', 'Фёдор Достоевский', 1866, 450.00, 1),
('Мастер и Маргарита', 'Михаил Булгаков', 1967, 600.00, 0);


-- Создаем пользователя для приложения (лучше использовать ограниченного пользователя)
CREATE USER IF NOT EXISTS 'WebAppUser'@'localhost' IDENTIFIED BY 'StrongP@ssw0rd';
GRANT SELECT, INSERT, UPDATE, DELETE ON BookCatalogDB.* TO 'WebAppUser'@'localhost';
FLUSH PRIVILEGES;