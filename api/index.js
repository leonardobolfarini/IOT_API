import express from "express";

const app = express();
const port = 3000;

app.use(express.json());

app.get("/", (req, res) => {
  res.send("Detectou um carro.");
});

app.post("/", (req, res) => {
  const { detected } = req.body;

  if (detected == false) {
    res.send("error");
  }

  res.send("ok");
});

app.listen(port, () => {
  console.log(`Example app listening on port ${port}`);
});
