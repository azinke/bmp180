# BMP180

The BMP180 is a high precison digital pressure sensors adapted for many applications such as vertical velocity indication, weather forecast, etc. It offers I²C interface for configuration and data retrieval.

This library is intended to simplify the usage of the sensor. With accuracy in mind, this library is build around the kalman filter for state estimation.

## key features

Features | Descriptions
:-------|:------------
Pressure range | 300 ... 1100hPa (+9000m ... -500m relating to sea level)
Supply voltage | 1.8 ... 3.6V (VDD) - 1.62V ... 3.6V (VDDio)
Low power | 5µA at 1 sample/second in standard mode
Low noise | 0.06hPa (0.5m) in ultra low power mode - 0.02hPa (0.17m) advanced resolution mode
Interface | I²C


## How to use this library


