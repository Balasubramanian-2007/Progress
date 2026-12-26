import express from 'express';
import {createUser,createWallet,transaction} from '../controller/transaction.js';

const router=express.Router();
router.post("/createUser",createUser);
router.post("/createWallet",createWallet);
router.post("/transaction",transaction);

export default router;
