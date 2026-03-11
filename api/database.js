import pg from "pg";
import dotenv from "dotenv";

dotenv.config();

export async function DbConnection() {
  const { Client } = pg;
  const client = new Client({ connectionString: process.env.URL_DATABASE });

  await client.connect();

  return client;
}
