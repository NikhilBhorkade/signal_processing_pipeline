import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("../dataset/sensor_log.csv")

print("========== First 10 Samples ==========")
print(df.head(10))

print("\n========== Statistics ==========")
print(df.describe())

dt = df["timestamp_s"].diff()

print("\nAverage sampling interval:", dt.mean())
print("Minimum interval:", dt.min())
print("Maximum interval:", dt.max())

print("\n========== Dropouts ==========")
print(df[dt > 0.02])

encoder_diff = df["encoder_count"].diff()

print("\n========== Encoder Step Sizes ==========")
print(encoder_diff.value_counts().head(20))

# ----------------------------
# Plot acceleration
# ----------------------------
plt.figure(figsize=(10,4))
plt.plot(df["timestamp_s"], df["accel_x_mss"])
plt.title("Acceleration")
plt.xlabel("Time (s)")
plt.ylabel("Acceleration (m/s²)")
plt.grid(True)

# ----------------------------
# Plot encoder
# ----------------------------
plt.figure(figsize=(10,4))
plt.plot(df["timestamp_s"], df["encoder_count"])
plt.title("Encoder Counts")
plt.xlabel("Time (s)")
plt.ylabel("Counts")
plt.grid(True)

# ----------------------------
# Plot sampling interval
# ----------------------------
plt.figure(figsize=(10,4))
plt.plot(dt)
plt.title("Sampling Interval")
plt.xlabel("Sample")
plt.ylabel("dt (s)")
plt.grid(True)

plt.show()