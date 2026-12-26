CREATE TABLE user(
    user_id INT PRIMARY KEY,
    user_name VARCHAR(100) NOT NULL,
    email VARCHAR(200) UNIQUE NOT NULL,
    mobile_number VARCHAR(12) UNIQUE NOT NULL, --10 + 2 for country codes
    password_hash TEXT not NULL --It want to be hashes using Bcrypt in the backend with salt rounds > 10 for good protection
);

CREATE TABLE wallet(
    wallet_id SERIAL PRIMARY KEY,
    user_id INT UNIQUE NOT NULL,
    balance INT NOT NULL,
    FOREIGN KEY(user_id) REFERENCES user(user_id)
);

CREATE TABLE transactions(
    transaction_id SERIAL PRIMARY KEY,
    wallet_id INT NOT NULL, --sender
    rwallet_id INT NOT NULL,
    amount INT CHECK(amount>0),
    status CHAR DEFAULT 'P' CHECK(status IN ('P','F','S')),
    timeOfTransaction TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(wallet_id) REFERENCES wallet(wallet_id),
    FOREIGN KEY(rwallet_id) REFERENCES wallet(wallet_id)
);

CREATE INDEX idx_transactions_wallet ON transactions(wallet_id);

CREATE INDEX idx_transactions_rwallet ON transactions(rwallet_id);