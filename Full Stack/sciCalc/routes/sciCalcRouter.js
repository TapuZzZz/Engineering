const express = require("express");
const controller = require("../controllers/sciCalcController");

const router = express.Router();

router.get("/sin", controller.sin);
router.get("/cos", controller.cos);
router.get("/log", controller.log);
router.get("/pow", controller.pow);

module.exports = router;