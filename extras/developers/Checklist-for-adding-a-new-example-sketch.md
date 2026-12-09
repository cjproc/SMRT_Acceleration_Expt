## Adding a new example sketch to the library

- Create new sketchs in `examples/` if it should be directly run by a user. Otherwise sketches can go in `extras/` as documentation.
- The sketch must be in a subdirectory e.g. `examples/NewSketch/NewSketch.ino` following the Arduino specification for naming.
- The sketch must have a `sketch.yaml` alongside it i.e. `examples/NewSketch/sketch.yaml`.
- The sketch must compile (and ideally run on the default target without intervention).
