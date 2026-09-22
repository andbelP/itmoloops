# ITMO Loops

ITMO Loops is a command-line tool for music synthesis from a DSL score. It reads a text file in the **ITMO Loops** format and renders a `.wav` file.

```sh
./itmoloops score.txt music.wav
```

Features:

1. Reads a score file.
2. Builds an internal track model (instruments, effects, patterns, timing).
3. Renders a mono audio signal and writes a valid WAV file at [sample rate](https://en.wikipedia.org/wiki/Sampling_(signal_processing)#Sampling_rate) 44.1 kHz and [bit depth](https://en.wikipedia.org/wiki/Audio_bit_depth) 16-bit.

## Format

Tracks are written in a dedicated [DSL](https://en.wikipedia.org/wiki/Domain-specific_language) designed for **ITMO Loops**.

- The **ITMO Loops** format supports comments. Lines starting with `#` are comments to the end of the line.

- Indentation and newlines do not affect the composition semantics.

```
bpm 120

instrument sax sampler
    sample=./samples/sax.wav
    root=C5
    loop=8893,9229
    attack=0.001
    release=0.05
    effect echo delay=0.3 decay=0.2
end

pattern main resolution 8
    00 sax D5  2 50
    05 sax E5  2 50
    08 sax F5  2 50
    13 sax G5  2 50
    16 sax E5  4 50
    23 sax C5  2 50
    28 sax D5  8 50
end
```
[lick.webm](https://github.com/user-attachments/assets/7c95400a-e7a6-4870-9f5a-72cf58f91462)

You can find more examples in [examples/](./examples/) to test and demonstrate the program.

### Time and Patterns (`pattern`)

```
pattern pattern2 resolution 8
    00 inst C5  2 50
end

pattern pattern1 resolution 8
    02 @pattern2
    00 inst C5  2 50
end

pattern main 1
    04 inst C5  8 50
    00 @pattern1
end
```

A pattern is a named block of commands. Patterns let you group repeated actions, similar to functions in C++. Commands inside a pattern may be written in any order, not necessarily chronological.

Using a pattern (`@name`) schedules its contents to play at the specified time. A pattern can be used only after it is defined.

The pattern named `main` is the entry point of the composition. Playback starts from it. The total length is determined by the end of the last note within this pattern.

Time is measured in units. A unit is a fixed fraction of a beat:

- `1 beat` = `60 seconds` / `bpm`
- `1 unit` = `1 beat` / `resolution`

The `resolution` parameter is set in the pattern declaration and defines how many parts one beat is divided into.

The `bpm` parameter is global and should be set once at the top of the file.

Pattern duration and note spacing inside it are fixed. When using the same pattern in different places, only its relative start time changes.

### Notes

Notes specify when and what an instrument should play. The format is:

```
<start> <instrument> <pitch> <duration> <velocity>
```

| Field       | Example     | Description |
|-------------|-------------|-------------|
| `start`     | `00`        | Note start time in units. |
| `instrument`| `sax`       | Instrument name to play on. |
| `pitch`     | `C5`        | Note pitch. |
| `duration`  | `2`         | Note duration in units. |
| `velocity`  | `50`        | Relative loudness from 0 to 100. |

Each note produces a separate instrument voice. Overlapping notes on the same instrument are polyphonic and play simultaneously as independent voices.

### Instruments (`instrument`)

```
instrument <name> <type>
    <params...>
    <effects...>
end
```

| Field       | Example          | Description |
|-------------|------------------|-------------|
| `name`      | `my_cool_piano`  | Instrument name. |
| `type`      | `sampler`        | Type (listed below). |
| `params...` |                  | Key-value pairs `<key>=<value>`. Available keys depend on the instrument type. |
| `effects...`|                  | List of [effects](#effects). |

All instruments have an [Attack-Release](https://en.wikipedia.org/wiki/Envelope_(music)#ADSR) envelope (without Decay and Sustain) controlled by `attack` and `release`. By default they are `0`.

All instruments support polyphony: they can play multiple notes at the same time.

Supported instruments (4):

#### 1. `sampler`

Loads a WAV file and plays it at target pitch by speeding up or slowing down.

| Param    | Example       | Description |
|----------|---------------|-------------|
| `sample` | `./bass.wav`  | Path to file. |
| `root`   | `C5`          | Root note (the pitch of the original recording). |
| `loop`   | `1233,6735`   | Start and end of the loop region in samples. Optional. |
| `attack` | `0.05`        | Attack time in seconds. |
| `release`| `0.1`         | Release time in seconds. |

> To change pitch, resample the audio. The resampling ratio equals the frequency ratio between target and root notes.
>
> For example, the ratio for `C6` to `C5` is 2 (one octave).
>
> Playback speed and pitch are proportional: if you play every second sample, the sound becomes twice shorter and one octave higher.

Playback is limited by the note duration. If a note ends before the file does, playback stops.

The sampler can have a loop region (`loop`) where a part of the sample repeats.
In that case, `[0; loop_start)` plays once, then `[loop_start; loop_end]` is repeated.
If `loop` is not provided, the file is played once from start to end.

#### 2. `square`

A [wave oscillator](https://en.wikibooks.org/wiki/Sound_Synthesis_Theory/Oscillators_and_Wavetables) with a square waveform.

![](https://github.com/user-attachments/assets/75056162-059f-420f-aaa0-2167e30f501f)

| Param   | Example  | Description |
|---------|----------|-------------|
| `duty`  | `50`     | [Duty cycle](https://en.wikipedia.org/wiki/Duty_cycle), 0..100. |
| `attack`| `0.05`   | Attack time in seconds. |
| `release`| `0.1`   | Release time in seconds. |

#### 3. `sine`, `triangle`

Oscillators with sine and triangle waveforms.

![](https://github.com/user-attachments/assets/c575870f-f1af-4d25-bd37-1f8d1dc9aede)

| Param    | Example  | Description |
|----------|----------|-------------|
| `attack` | `0.05`   | Attack time in seconds. |
| `release`| `0.1`    | Release time in seconds. |

### Effects

Effects are declared inside an instrument block using:

```
effect <type> <params...>
```

Effects are applied per-instrument after summing all of its voices (notes).
An instrument can have multiple effects at once; they are applied in the declared order.

Supported effects (3):

#### 1. `gain`

Adjusts loudness by multiplying the signal:

```
y(t) = gain * x(t)
```

| Param | Example | Description |
|-------|---------|-------------|
| `gain`| `0.4`   | Gain factor. |

#### 2. `echo`

[Echo](https://ptolemy.berkeley.edu/eecs20/week7/echo.html) repeats the signal with delay and decay:

```
y(t) = x(t) + decay * x(t - delay)
```

| Param  | Example | Description |
|--------|---------|-------------|
| `delay`| `0.4`   | Delay before the repeat, seconds. |
| `decay`| `0.2`   | Decay factor. `0.1` => the echo is 10x quieter. |

#### 3. `tremolo`

Amplitude modulation over time. Periodically makes the sound quieter/louder using a sinusoidal law:

```
y(t) = x(t) * (1 - depth + depth * sin(2 * pi * freq * t))
```

| Param | Example | Description |
|-------|---------|-------------|
| `freq`| `100`   | Modulation frequency. |
| `depth`| `0.5`  | Modulation depth. |

## A Bit of Audio Theory

- Sound is a time-varying signal. Digitally it is a sequence of numbers, each describing amplitude at a specific time. Frequency defines pitch. Amplitude defines loudness.

- Notes are frequencies. For convenience, see [notes.txt](./notes.txt) in the repo root mapping note names to frequencies.

- An instrument is a function that generates an audio signal from a stream of notes over time.

- An effect is a function that transforms an audio signal.

The project’s rendering pipeline:

```
Notes -> Instrument -> Audio -> Effect1 -> Effect2 -> ... }
Notes -> Instrument -> Audio -> Effect1 -> Effect2 -> ... } Final mix
Notes -> Instrument -> Audio -> Effect1 -> Effect2 -> ... }
```

## Notes

- WAV can encode audio in various ways and at various sample rates. This project targets mono 44.1 kHz 16-bit read/write.

- The architecture is extensible and supports adding new instruments and effects.

- Responsibilities are separated into components: DSL parsing, timing model, voice generation, effects processing, and WAV export.

## References

1. [Digital Audio - Wikipedia](https://en.wikipedia.org/wiki/Digital_audio)

2. [WAV - Wikipedia](https://en.wikipedia.org/wiki/WAV)

3. [Wave File Specifications - McGill University](https://mmsp.ece.mcgill.ca/Documents/AudioFormats/WAVE/WAVE.html)

4. [Oscillators and wavetables - Wikibooks](https://en.wikibooks.org/wiki/Sound_Synthesis_Theory/Oscillators_and_Wavetables)

5. [Understanding sound - Wikibooks](https://en.wikibooks.org/wiki/Digital_Music_Composition/Understanding_Sound)

5. [What is Sampling? - YouTube, Berkley Online](https://youtu.be/sDnw4FFTb6Q)

6. [Factory method pattern - Wikipedia](https://en.wikipedia.org/wiki/Factory_method_pattern)
