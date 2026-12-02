# COZMIC — User Manual

**Four asynchronous delay lines.** An ambient tool by zwabo, built with Max gen~, inspired by the Soma Labs Cosmos.

For zwabo's V.2 (plugin version number to set) · December 2026 edition · DRAFT

> [!WARNING] Draft for review
> This draft was written from zwabo's README and TTL of V.2 (zwaba/COZMICS, 2024-10-14), its two factory presets and
> the forum thread. Every box marked **To fill** needs João's (or zwabo's) words: nothing there is known from a source
> yet. Where a box says **from the code**, it was read in the gen~ code of the build MOD has today (before V.2): to
> confirm by playing.

## 1. What COZMIC does

COZMIC records what you play into **four delay lines that run asynchronously** and feeds them back into themselves, with
a **crossfeed** between the lines. zwabo describes it as an "ambiant tool with 4 asynchronous delay lines, a crossfeed
between the lines and more features", inspired by the Soma Labs Cosmos.

* Delay lines 1 and 2 can play **in reverse** and at **half, normal or double speed**.
* Delay lines 3 and 4 come in with the **Double** knob.
* With **Feedback** at its maximum, what is recorded loops forever.
* A **filter** (low-pass one way, high-pass the other) and a slight **distortion** sit in the feedback loop.

> [!WARNING] To fill
> What COZMIC sounds like and what it is good for, in two or three sentences, for someone who has never used the
> Cosmos. A demo video if there is one (the forum thread has none).

## 2. Quick start

1. **Add COZMIC** to a pedalboard, after your instrument. It is stereo in and stereo out.
2. **Load the preset SIMPLE 2500 ms.** Mix at 1, Feedback at maximum (infinite loop), Time 2500 ms.
3. **Turn REC on** and play: the inputs are recorded into the delay lines.
4. **Turn the Double knob up** to bring in delay lines 3 and 4. With Time at 4000 ms too, you have the preset DOUBLE 4000 ms.

    ![Turning Double up, then Time to 4000 ms: from SIMPLE 2500 ms to DOUBLE 4000 ms, and back](images/zwabo-cozmic-quickstart.webp)

5. **Press Reset** to fade out and clear the delay lines. The fade lasts as long as the Time setting.

> [!WARNING] To fill
> Check these steps on a unit: what happens when REC is turned off (does the loop keep playing?), and where REC, Reverse
> and Reset are on the Dwarf (they are not on the pedal's panel). **From the code:** with REC off, the inputs are not
> sent into the delay lines.

## 3. The controls

![The COZMIC pedal](../../custom-ttl/zwabo-cozmic/modgui/screenshot.png)

The footswitch on the pedal turns the plugin on and off (bypass). The seven knobs on the panel are Mix, Time, Feedback,
Crossfeed, Speed, Filter and Double. The other controls (REC, Reverse, Disto, Filter On, Reset) are in the
plugin's settings and can be assigned to the device's actuators.

### On the panel

| Control | Range (default) | What it does |
| ----- | ----- | ----- |
| Mix | 0 to 1 (0.5) | Wet/dry mix. |
| Time | 100 to 10000 ms (2500) | The time of the delay lines. |
| Feedback | 0 to 1 (1) | How much goes back into the delay lines. 1 is an infinite loop. |
| Crossfeed | 0 to 1 (0) | Delay 1 and delay 2 feed each other, and delay 3 and delay 4 feed each other. |
| Speed | Half speed, Normal, Double speed (Normal) | Playback speed of delay lines 1 and 2: ½×, 1× or 2×. |
| Filter | −100 to 100 (0) | From −100 to 0 a low-pass filter, from 0 to 100 a high-pass filter. |
| Double | 0 to 1 (0) | The volume of delay lines 3 and 4. |

### In the settings

| Control | Range (default) | What it does |
| ----- | ----- | ----- |
| REC | on/off (off) | Records the inputs into the delay lines. |
| Reverse | on/off (off) | Plays delay lines 1 and 2 in reverse. |
| Disto | 0 to 2 (0) | Adds a slight distortion in the feedback loop. |
| Filter On | on/off (off) | Turns the filter on. |
| Reset | momentary (off) | Fades out and resets the audio buffers. The fade lasts as long as the Time setting. |

> [!WARNING] To fill
> * **Mix:** which end is dry and which is wet? (Both V.2 presets set it to 1.)
> * **Disto:** the README says "slight distortion"; what do 1 and 2 sound like? **From the code:** it changes a gain
>   in the feedback loop.
> * **Filter and Filter On:** does the Filter knob do anything while Filter On is off? **From the code:** Filter On
>   switches the signal between a path with the filter and one without.
> * **Time:** does turning it change the delay lines at once, or only after the next recording?

## 4. Clearing the delay lines

With Feedback at 1 the delay lines never empty by themselves. To clear them, press **Reset**: the sound fades out and the
buffers are reset. The fade lasts as long as the **Time** setting (zwabo's README for V.2). zwabo, in the forum thread
(2024-05-24): "for the buffer to empty, you have to wait for the duration of Time."

zwabo also wrote that playing with Reset is part of the sound: "sometimes it's nice to play randomly with the RESET
parameter."

## 5. Recipes

### SIMPLE 2500 ms (factory preset)

Mix 1 · Time 2500 ms · Feedback 1 · Crossfeed 0 · Speed Normal · Double 0 · Filter off · Disto 0.
Two delay lines looping forever, without delay lines 3 and 4.

### DOUBLE 4000 ms (factory preset)

Mix 1 · Time 4000 ms · Feedback 1 · Crossfeed 0 · Speed Normal · Double 1 · Filter off · Disto 0.
Longer lines, with delay lines 3 and 4 at full volume.

> [!WARNING] To fill
> Three or four more recipes from playing it (for example Reverse with Half speed, Crossfeed up, the filter in the
> loop), each with the knob positions and one sentence on the result.

## 6. Tips

**Randomise it with CV.** In the forum thread, Steve Lawson assigned Reverse and REC to CV sources to randomise them.

**Clear the delay lines faster.** A forum tip from Kevin (2024-06-29): record silence into the delay lines. Put the MOD
white noise generator with its volume all the way down into COZMIC's input, and reduce the delay time to make it faster.

> [!WARNING] To fill
> Check both tips on a unit before keeping them.

## 7. Questions & answers

### How do I clear what is in the delay lines?

Press **Reset**: it fades out over the Time setting and resets the buffers. See [Clearing the delay lines](#clearing-the-delay-lines).

### Does it run on the MOD Duo and Duo X?

zwabo's README says it was built for the MOD Dwarf. In the store it is built for the MOD Dwarf, MOD Duo X and MOD Duo.

> [!WARNING] To fill
> Is it tested on the Duo and Duo X, and how much of the DSP does it use?

## 8. Specifications

| Field | Value |
| ----- | ----- |
| Plugin version | To set (zwabo's V.2) |
| Type | Delay |
| Audio | Stereo in, stereo out |
| Platforms | MOD Dwarf, MOD Duo X, MOD Duo |
| Developer | zwabo |
| Built with | Max gen~ |
| License | To fill: zwabo's repository says GPL-3.0, MOD's TTL says ISC |
| Source | [zwaba/COZMICS](https://github.com/zwaba/COZMICS) (zwabo) · [mod-audio/COZMICS](https://github.com/mod-audio/COZMICS) (MOD's fork) · [mod-audio/max-gen-plugins](https://github.com/mod-audio/max-gen-plugins) (MOD's build) |
| Forum | [COZMIC asynchronous delay lines](https://forum.mod.audio/t/cozmic-asynchronous-delay-lines/10801) |
