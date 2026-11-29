const express = require("express");
const sciCalcRouter = require("./routes/sciCalcRouter");

const app = express();

app.use("/scicalc", sciCalcRouter);

app.listen(3000, () => console.log("Server running on port 3000"));