import express from "express";
import bodyparser from "body-parser";
import { serve, setup } from "swagger-ui-express";
import cors from "cors";
import { DbConnection } from "./database.js";

const app = express();
const port = process.env.PORT || 3000;

app.use(cors());
app.use(bodyparser.json());

const swaggerDocument = {
  openapi: "3.0.0",
  info: {
    title: "Simple Device API",
    version: "1.0.0",
    description: "API with GET and POST endpoints for device data",
  },
  paths: {
    "/": {
      get: {
        summary: "Health check or welcome message",
        responses: {
          200: {
            description: "API is running",
            content: {
              "application/json": {
                schema: {
                  type: "object",
                  properties: {
                    message: { type: "string" },
                  },
                },
              },
            },
          },
        },
      },
    },
    "/data": {
      post: {
        summary: "Receive device data payload",
        requestBody: {
          required: true,
          content: {
            "application/json": {
              schema: {
                type: "object",
                properties: {
                  sensor_id: { type: "string" },
                  vehicles_detected: { type: "number" },
                  last_vehicle_distance: { type: "number" },
                  last_vehicle_estimation: { type: "number" },
                  green_time: { type: "number" },
                },
                required: ["sensor_id", "vehicles_detected", "last_vehicle_distance", "last_vehicle_estimation", "green_time"],
              },
              example: {
                sensor_id: "esp32-01",
                vehicles_detected: 5,
                last_vehicle_distance: 30,
                last_vehicle_estimation: 20,
                green_time: 24,
              },
            },
          },
        },
        responses: {
          200: {
            description: "Payload received",
            content: {
              "application/json": {
                schema: {
                  type: "object",
                  properties: {
                    status: { type: "string" },
                  },
                },
              },
            },
          },
        },
      },
      get: {
        summary: "Get data from database",
        responses: {
          200: {
            description: "Get data",
            content: {
              "application/json": {
                schema: {
                  type: "object",
                  properties: {
                    message: { type: "string" },
                  },
                },
              },
            },
          },
        },
      },
    },
  },
};

app.use("/api-docs", serve, setup(swaggerDocument));

app.get("/", (req, res) => {
  res.json({ message: "API is running" });
});

app.get("/data", async (req, res) => {
  const db = await DbConnection()

  const data = await db.query("SELECT * FROM sensor_detections;")

  res.json(data.rows)
})

app.post("/data", async (req, res) => {
  const db = await DbConnection();

  const { sensor_id, vehicles_detected, last_vehicle_distance, last_vehicle_estimation, green_time } = req.body;

  await db.query(
    `
    INSERT INTO sensor_detections (
      sensor_id,
      vehicles_detected,
      last_vehicle_distance,
      last_vehicle_estimation,
      green_time
    )
    VALUES ($1, $2, $3, $4, $5)
    `,
    [sensor_id, vehicles_detected, last_vehicle_distance, last_vehicle_estimation, green_time]
  );
  
  res.json({ status: "ok" });
});

app.listen(port, () => {
  console.log(`Server listening on http://localhost:${port}`);
  console.log(`Swagger docs available at http://localhost:${port}/api-docs`);
});
