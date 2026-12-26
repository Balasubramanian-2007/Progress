import { pg } from '../config/db';
import bcrypt from 'bcrypt';

const createUser=async(req,res)=>{
    const{user_id,user_name,email,mobile_number,password_hash}=req.body;
    try{
        const hashP=await bcrypt.hash(password_hash,10);
        const queryToInsert=await pg.query("INSERT INTO \"user\" VALUES($1,$2,$3,$4,$5) RETURNING *",[user_id,user_name,email,mobile_number,hashP]);
        if(queryToInsert.rowCount>0){
            console.log("Data inserted succesfully");
        }
        return res.Status(200).json({"Status":"User Record Created Succesfully"});
    }
    catch(err){
        return res.Status(500).json({"Error":"Internal Server error"});
    }
}
const createWallet = async (req, res) => {
    const { user_id, balance = 0 } = req.body;
    if (!user_id) {
        return res.status(400).json({ "Error": "user_id is required" });
    }
    try {
        const queryToInsert = await pg.query(
            "INSERT INTO wallet (user_id, balance) VALUES ($1, $2) RETURNING *",
            [user_id, balance]
        );

        if (queryToInsert.rowCount > 0) {
            console.log("Wallet created successfully");
        }

        return res.status(201).json({
            "Status": "Wallet Created Successfully",
            "wallet": queryToInsert.rows[0]
        });
    } catch (err) {
        console.error(err);

        if (err.code === '23505') { // Unique violation (user already has a wallet)
            return res.status(409).json({ "Error": "Wallet already exists for this user" });
        }
        if (err.code === '23503') { // Foreign key violation (user_id does not exist)
            return res.status(404).json({ "Error": "User not found" });
        }
        return res.status(500).json({ "Error": "Internal Server error" });
    }
};

const transaction=async(req,res)=>{
    let {senderID,receiverID,amount}=req.body;
    amount=BigInt(amount);
    try{
        const queryToCheckSenderBalance=await pg.query("SELECT balance FROM wallet WHERE user_id=$1",[senderID]);
        if (queryToCheckSenderBalance.rows.length === 0) {
            return res.status(404).json({ "Error": "Sender wallet not found" });
        }

        const senderBalance=BigInt(queryToCheckSenderBalance.rows[0].balance);
        if(senderBalance<amount){
            return res.json({"Message":`Sorry you don't have enough balance to send ${amount}`});
        }
        const newSenderBalance=BigInt(senderBalance-amount);
        const updateSenderBalance=await pg.query("UPDATE wallet SET balance=$1 WHERE user_id=$2",[newSenderBalance,senderID]);
        if(updateSenderBalance.rowCount==1){
            console.log("Sender Balance updated properly !");
        }
        else{
            console.log("There is a error occured in sender balance updation...");
        }

        const queryToCheckReceiverBalance=await pg.query("SELECT balance FROM wallet WHERE user_id=$1",[receiverID]);
        if (queryToCheckReceiverBalance.rows.length === 0) {
            return res.status(404).json({ "Error": "Sender wallet not found" });
        }

        const receiverBalance=BigInt(queryToCheckSenderBalance.rows[0].balance);
        const newReceiverBalance=receiverBalance+amount;
        const updateReceiverBalance=await pg.query("UPDATE wallet SET balance=$1 WHERE user_id=$2",[newReceiverBalance,receiverID]);
        if(updateReceiverBalance.rowCount==1){
            return res.json({Status:200,"Message":"Transaction Successful","Balance":newSenderBalance.toString()});
        }
        else{
            console.log("Error occured during receiver updation");
        }
    }
    catch (err) {
        console.error("Transaction error:", err);
        // PostgreSQL CHECK constraint violation(balance went negative or amount <= 0)
        if (err.code === '23514') {
            return res.status(400).json({ "Error": "Invalid transaction amount or insufficient funds" });
        }
        return res.status(500).json({ "Error": "Internal Server Error" });
    }
}

export {createUser,createWallet,transaction};