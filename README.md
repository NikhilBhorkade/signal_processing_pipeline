# ROS2 Signal Processing Pipeline

A modular signal processing pipeline developed using **C++17**, **ROS2 Humble**, and **Python**. The project includes a reusable header-only signal processing library, custom ROS2 interfaces, real-time ROS2 nodes, Python bindings using **pybind11**, and offline analysis of a real sensor dataset.

---

# Project Overview

This project demonstrates how to:

- Build reusable signal processing filters in C++
- Process signals in real time using ROS2
- Create custom ROS2 messages
- Generate Python bindings using pybind11
- Analyze real logged sensor data
- Compare offline filtering with live ROS2 processing

---

# Features

## Signal Processing Library

Implemented as a reusable header-only C++ library.

Filters implemented:

- Moving Average Filter
- First Order Low Pass Filter
- Median Filter

---

## ROS2 Nodes

### signal_publisher

Publishes simulated noisy sensor data on:

```
/raw_signal
```

---

### signal_processor_cpp

Subscribes to

```
/raw_signal
```

Processes the signal using the Moving Average filter.

Publishes

```
/filtered_signal
```

using a custom ROS2 message.

---

## Custom ROS2 Interface

Custom message:

```
SensorData.msg
```

Fields:

```text
builtin_interfaces/Time stamp

float64 raw_signal

float64 filtered_signal

float64 dt
```

---

## Python Bindings

The filtering library is exposed to Python using **pybind11**, allowing the same C++ implementation to be used in Python scripts.

---

## Dataset Analysis

The provided dataset

```
dataset/sensor_log.csv
```

contains approximately 60 seconds of logged sensor data including:

- Encoder counts
- IMU acceleration
- Timestamp jitter
- Sample dropouts
- Quantization effects

Python scripts analyze the dataset and visualize its characteristics.

---

# Repository Structure

```text
signal_processing_pipeline/
├── dataset
│   ├── sensor_log.csv
│   └── filtered_output.csv
│
├── report
│   └── report.md
│
├── ros2_ws
│   └── src
│       ├── signal_interfaces
│       ├── signal_processor_cpp
│       ├── signal_processor_python
│       └── signal_publisher
│
├── scripts
│   ├── analyze_dataset.py
│   └── compare_cpp_python.py
│
├── signal_processing_lib
│   ├── bindings
│   ├── examples
│   ├── include
│   ├── src
│   └── tests
│
├── README.md
└── .gitignore
```

---

# Requirements

- Ubuntu 22.04
- ROS2 Humble
- CMake 3.10+
- C++17
- Python 3.10
- pybind11
- NumPy
- Pandas
- Matplotlib

---

# Build the Signal Processing Library

```bash
cd signal_processing_pipeline/signal_processing_lib

mkdir build

cd build

cmake ..

make
```

---

# Run Example Program

```bash
cd signal_processing_pipeline/signal_processing_lib/build

./filter_example
```

---

# Filter the Real Dataset

```bash
cd signal_processing_pipeline/signal_processing_lib/build

./dataset_filter
```

This generates

```
dataset/filtered_output.csv
```

Example output:

```
Filtering complete!
```

---

# Build the ROS2 Workspace

```bash
cd signal_processing_pipeline/ros2_ws

source /opt/ros/humble/setup.bash

colcon build

source install/setup.bash
```

---

# Run ROS2 Publisher

```bash
ros2 run signal_publisher signal_publisher
```

---

# Run ROS2 Processor

Open another terminal.

```bash
source /opt/ros/humble/setup.bash

source install/setup.bash

ros2 run signal_processor_cpp signal_processor
```

---

# Verify Running Nodes

```bash
ros2 node list
```

Expected output

```
/signal_publisher

/signal_processor
```

---

# Verify Topics

```bash
ros2 topic list
```

Expected output

```
/raw_signal

/filtered_signal
```

---

# Verify Topic Frequency

```bash
ros2 topic hz /raw_signal
```

Expected

```
10 Hz
```

Similarly

```bash
ros2 topic hz /filtered_signal
```

Expected

```
10 Hz
```

---

# View Raw Signal

```bash
ros2 topic echo /raw_signal
```

Example

```text
data: 45.72
---
data: 38.15
---
```

---

# View Filtered Signal

```bash
ros2 topic echo /filtered_signal
```

Example

```text
stamp:
  sec: 1784735700
  nanosec: 208125498

raw_signal: 56.17

filtered_signal: 54.55

dt: 0.01
```

---

# Show Custom Message

```bash
ros2 interface show signal_interfaces/msg/SensorData
```

Output

```text
builtin_interfaces/Time stamp

float64 raw_signal

float64 filtered_signal

float64 dt
```

---

# Analyze Dataset

Activate the Python environment

```bash
source venv/bin/activate
```

Run

```bash
cd scripts

python analyze_dataset.py
```

The script computes

- Dataset statistics
- Sampling interval
- Timestamp jitter
- Encoder quantization
- Sensor dropout detection

It also generates plots for

- Acceleration
- Encoder counts
- Sampling interval

---

# Compare C++ and Python Results

Run

```bash
python compare_cpp_python.py
```

The script compares

- Raw signal
- Moving Average filtered output

between

- C++ implementation
- Python implementation

---

# Dataset Analysis Summary

Dataset duration

Approximately

```
60 seconds
```

Samples

```
11808
```

Average sampling interval

```
0.00508 s
```

Minimum interval

```
0.00364 s
```

Maximum interval

```
0.15727 s
```

Detected characteristics

- Non-uniform timestamps
- Sensor jitter
- Approximately 150 ms dropout
- Encoder quantization
- High-frequency acceleration noise

---

# ROS2 Pipeline

```text
                 +------------------+
                 | signal_publisher |
                 +--------+---------+
                          |
                          |
                    /raw_signal
                          |
                          |
                          v
                +-------------------+
                | signal_processor  |
                | Moving Average    |
                +---------+---------+
                          |
                          |
                 /filtered_signal
                          |
                          |
                          v
                  ROS2 Subscriber
```

---

# Filters Implemented

## Moving Average

Computes the average of the previous N samples.

Advantages

- Removes random noise
- Simple implementation
- Stable output

Disadvantages

- Introduces latency

---

## Low Pass Filter

Implements exponential smoothing.

Advantages

- Fast
- Lightweight
- Good for embedded systems

---

## Median Filter

Replaces each sample with the median value of a sliding window.

Advantages

- Removes spikes
- Robust to outliers

---

# Validation

The implementation was verified using

```bash
ros2 node list
```

```bash
ros2 topic list
```

```bash
ros2 topic hz
```

```bash
ros2 topic echo
```

```bash
ros2 interface show
```

The ROS2 publisher and processor successfully exchanged data using the custom message at approximately **10 Hz**.

---

# Future Improvements

- Dynamic filter parameter tuning
- Additional filter types (Kalman, Butterworth)
- ROS2 lifecycle nodes
- Real sensor integration
- RViz visualization
- PlotJuggler integration

---

# Author

**Nikhil Bhorkade**

B.E. Robotics and Automation Engineering

Savitribai Phule Pune University

Skills:

- ROS2
- C++
- Python
- Signal Processing
- SLAM
- Autonomous Navigation
- Gazebo
- MoveIt2

---
