
CREATE DATABASE IF NOT EXISTS PollVotingDB;

USE PollVotingDB;

CREATE TABLE IF NOT EXISTS users
(
    voter_id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(100) NOT NULL,
    password VARCHAR(255) NOT NULL
);

CREATE TABLE IF NOT EXISTS admins
(
    admin_id INT PRIMARY KEY AUTO_INCREMENT,
    username VARCHAR(50) UNIQUE NOT NULL,
    password VARCHAR(255) NOT NULL
);

CREATE TABLE IF NOT EXISTS parties
(
    party_id INT PRIMARY KEY AUTO_INCREMENT,
    party_name VARCHAR(100) UNIQUE NOT NULL
);

CREATE TABLE IF NOT EXISTS votes
(
    vote_id INT PRIMARY KEY AUTO_INCREMENT,
    voter_id INT UNIQUE NOT NULL,
    party_id INT NOT NULL,
    vote_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,

    FOREIGN KEY (voter_id)
        REFERENCES users(voter_id),

    FOREIGN KEY (party_id)
        REFERENCES parties(party_id)
);

-- Voter ID starts from 1001 when the table is empty
ALTER TABLE users AUTO_INCREMENT = 1001;

-- Default political parties
INSERT IGNORE INTO parties (party_name)
VALUES
('BJP'),
('Congress'),
('NCP'),
('Shiv Sena');

-- Default admin account
INSERT IGNORE INTO admins (username, password)
VALUES ('admin', 'admin123');

-- Verify database tables
SHOW TABLES;

SELECT * FROM parties;

SELECT * FROM admins;
