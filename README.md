Some examples of using our DSP code library

### [fmdemod.cc](fmdemod.cc)

[Frequency modulation](https://en.wikipedia.org/wiki/Frequency_modulation) [demodulation](https://en.wikipedia.org/wiki/Demodulation) of commercial [FM broadcasting](https://en.wikipedia.org/wiki/FM_broadcasting).

```
REGION=1
FREQ=106.4M
GAIN=20
IRATE=2400000
MRATE=480000
ORATE=48000
rtl_sdr -f $FREQ -g $GAIN -s $IRATE - | ./fmdemod $IRATE $MRATE $ORATE $REGION | aplay -t raw -c 1 -r $ORATE -f float
```

If a strong station sounds noisy, the dongle may be overloaded: lower the gain. Weak stations need more.

Choose rates that divide evenly, ```IRATE``` by ```MRATE``` and ```MRATE``` by ```ORATE```, as anything else adds noise.

### [fmstereo.cc](fmstereo.cc)

[Frequency modulation](https://en.wikipedia.org/wiki/Frequency_modulation) [demodulation](https://en.wikipedia.org/wiki/Demodulation) of commercial [stereo](https://en.wikipedia.org/wiki/Stereophonic_sound) [FM broadcasting](https://en.wikipedia.org/wiki/FM_broadcasting).

```
REGION=1
FREQ=106.4M
GAIN=20
IRATE=2400000
MRATE=480000
ORATE=48000
rtl_sdr -f $FREQ -g $GAIN -s $IRATE - | ./fmstereo $IRATE $MRATE $ORATE $REGION | aplay -t raw -c 2 -r $ORATE -f float
```

For lower CPU usage and fewer underruns, choose lower rates and avoid PulseAudio:
```
REGION=1
FREQ=106.4M
GAIN=20
IRATE=1024000
MRATE=256000
ORATE=32000
DEVICE=$(aplay -L | grep -m1 sysdefault)
rtl_sdr -f $FREQ -g $GAIN -s $IRATE - | ./fmstereo $IRATE $MRATE $ORATE $REGION | aplay -t raw -c 2 -r $ORATE -f float -D $DEVICE
```

### [fdzp.cc](fdzp.cc)

Interpolation via frequency-domain zero padding.

Use gnuplot to look at the example:
```
plot "< ./fdzp" u 2:3 w p pt 4 t "Data", "< ./fdzp" u 4:5 w l t "FDZP"
```
![fdzp.png](fdzp.png)

### [hermite.cc](hermite.cc)

Interpolation using [Cubic Hermite Spline](https://en.wikipedia.org/wiki/Cubic_Hermite_spline).

Use gnuplot to look at the example:
```
plot "< ./hermite" u 1:2 w p pt 4 t "Data", "< ./hermite" u 1:3 w l t "Hermite"
```
![hermite.png](hermite.png)

### [hermite2.cc](hermite2.cc)

Interpolation in 2D using [Cubic Hermite Spline](https://en.wikipedia.org/wiki/Cubic_Hermite_spline).

Use gnuplot to look at the example:
```
plot "< ./hermite2" u 2:3 w p pt 4 t "Data", "< ./hermite2" u 4:5 w l t "Hermite"
```
![hermite2.png](hermite2.png)

### [uniform.cc](uniform.cc)

Comparing interpolation between [Uniform Cubic Hermite Spline](https://en.wikipedia.org/wiki/Cubic_Hermite_spline#Catmull%E2%80%93Rom_spline) and [Uniform Natural Cubic Spline](https://en.wikipedia.org/wiki/Spline_(mathematics)#Algorithm_for_computing_natural_cubic_splines).

Use gnuplot to look at the example:
```
plot "< ./uniform" u 1:2 w p pt 4 t "Data", "< ./uniform" u 1:3 w l t "Hermite", "< ./uniform" u 1:4 w l t "Natural"
```
![uniform.png](uniform.png)

### [cdc.cc](cdc.cc)

Fs/4 [Complex down conversion](https://en.wikipedia.org/wiki/Digital_down_converter)

### [hilbert.cc](hilbert.cc)

[Discrete Hilbert transform](https://en.wikipedia.org/wiki/Hilbert_transform#Discrete_Hilbert_transform)

### [nclms.cc](nclms.cc)

Channel estimation using the [Normalized Complex Least Mean Squares filter](https://en.wikipedia.org/wiki/Least_mean_squares_filter)

![nclms.png](nclms.png)

