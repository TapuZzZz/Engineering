const SciCalc = require("../models/SciCalc");

const calc = new SciCalc();

function readNumber(value) {
    const num = Number(value);
    if (value === undefined || value === "" || isNaN(num)) {
        throw new Error("missing or invalid number");
    }
    return num;
}

function sendResult(res, compute) {
    try {
        res.json({ result: compute() });
    } catch (err) {
        res.status(400).json({ error: err.message });
    }
}

const sin = (req, res) => sendResult(res, () => calc.sin(readNumber(req.query.x)));
const cos = (req, res) => sendResult(res, () => calc.cos(readNumber(req.query.x)));
const log = (req, res) => sendResult(res, () => calc.log(readNumber(req.query.x)));
const pow = (req, res) => sendResult(res, () =>
    calc.pow(readNumber(req.query.base), readNumber(req.query.exp)));

module.exports = { sin, cos, log, pow };