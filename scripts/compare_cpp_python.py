import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv("../dataset/filtered_output.csv")

plt.figure(figsize=(12,5))

plt.plot(
    df["timestamp_s"],
    df["raw_signal"],
    label="Raw Signal",
    alpha=0.5
)

plt.plot(
    df["timestamp_s"],
    df["filtered_signal"],
    linewidth=2,
    label="C++ Moving Average"
)

plt.xlabel("Time (s)")
plt.ylabel("Acceleration (m/s²)")
plt.title("Raw Signal vs C++ Moving Average Filter")

plt.grid(True)
plt.legend()

plt.savefig("../report/cpp_filter_result.png", dpi=300)

plt.show()