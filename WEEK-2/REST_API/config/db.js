import pkg from 'pg';
const {Pool}=pkg;

const pg=new Pool({
    user:"postgres",
    host:"localhost",
    database:"BankWallet",
    password:"",
    port:"5432"
});

export {pg};