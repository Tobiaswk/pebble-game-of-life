#!/usr/bin/env sh

run_build() {
    ~/bin/pebble/bin/pebble build
    ~/bin/pebble/bin/pebble install --emulator basalt
}

run_build

while inotifywait -e modify ./src/c/; do
    run_build
done
