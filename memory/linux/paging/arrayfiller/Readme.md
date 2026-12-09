# Experiment

1. run `setup.sh` or `setup2.sh` as root. `setup.sh` is tested on Debian 10
   with cgroup v1 while `setup2.sh` is tested on Debian 12 with cgroup v2. For
   instance, Debian 12 with cgroup v2, run

```sh
sudo ./setup2.sh
```

1. Run `arrayfillerbyrow` via `cgexec`, e.g.,

```sh
sudo time cgexec -g memory:cisc3320arrayfilldemo ./arrayfillerbyrow
```

1. Run `arrayfillerbycolumn` via `cgexec`

```sh
sudo time cgexec -g memory:cisc3320arrayfilldemo ./arrayfillerbycolumn
```

1. While the `arrayfillerbycolumn` is running, run `showfaults.sh` to show
   page faults statistics. Alternatively, you can simply use `ps -o
min_flt,maj_flt PID` where `PID` is the process id of the
   `./arrayfillerbycolumn`.

## Replication and Variance

To ensure your observation is replicable and observe variance in 
experiment data, you may

1. repeat the experiment multiple times, and compute average and standard
   deviation.
1. for convenience, you may use `/usr/bin/time -f "%e"` to report real time
   in seconds. 
