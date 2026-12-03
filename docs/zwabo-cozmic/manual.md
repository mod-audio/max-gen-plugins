# COZMIC — User Manual

**Four asynchronous delay lines.** An ambient tool by zwabo, built with Max gen~, inspired by the Soma Labs Cosmos.

For the version with random speed (version number to set) · December 2026 edition · DRAFT

> [!WARNING] Draft for review
> Written from zwabo's own manual (COZMIC.pdf, December 2026), the source code and presets sent with it, and the forum
> thread. **From the code** marks what was read in the source and not yet checked by ear. Boxes marked **To fill** need
> João's (or zwabo's) words.

## 1. What COZMIC does

COZMIC records what you play into **four delay lines that run asynchronously**. Stop recording, and what is in them loops
forever.

* Delay lines 1 and 2 play at **half, normal or double speed**, or at a speed that **changes at random**.
* Delay lines 3 and 4 come in with the **Double** knob.
* The lines can play **in reverse** and feed each other (**Crossfeed**).
* A **filter** shapes the result: low-pass one way, high-pass the other.

> [!WARNING] To fill
> What COZMIC sounds like and what it is good for, in two or three sentences, for someone who has never used the
> Cosmos. A demo video if there is one (the forum thread has none).

## 2. Quick start

1. **Add COZMIC** to a pedalboard, after your instrument. It is stereo in and stereo out.
2. **Load the preset SIMPLE 2500 ms.** It has Mix at 1, so you hear only the delay lines.
3. **Turn REC on and play.** REC is in the plugin's settings (the gear icon); assign it to a footswitch to play with it.
4. **Turn REC off.** What you recorded loops forever.
5. **Turn the Double knob up** to bring in delay lines 3 and 4. With Time at 4000 ms too, you have the preset DOUBLE 4000 ms.

    ![Turning Double up, then Time to 4000 ms: from SIMPLE 2500 ms to DOUBLE 4000 ms, and back](images/zwabo-cozmic-quickstart.webp)

6. **Press Reset** to fade out and clear the delay lines.

## 3. How it works

| REC | Reset | What happens |
| ----- | ----- | ----- |
| On | Off | The inputs go into the delay lines. The Feedback knob sets how long they last. |
| Off | Off | Nothing new goes in. Feedback is at maximum, whatever the knob says: an infinite loop. |
| On or off | On | Feedback is 0: the sound fades out over the Time setting and the delay lines are cleared. |

## 4. The controls

![The COZMIC pedal](../../custom-ttl/zwabo-cozmic/modgui/screenshot.png)

The footswitch on the pedal turns the plugin on and off (bypass). The seven knobs are on the panel; the other controls are in
the plugin's settings and can be assigned to the device's actuators.

### On the panel

| Control | Range (default) | What it does |
| ----- | ----- | ----- |
| Mix | 0 to 1 (0.5) | Dry/wet mix. 0 is dry, 1 is only the delay lines. |
| Time | 100 to 10000 ms (2500) | The time of the delay lines. |
| Feedback | 0 to 1 (1) | How much goes back into the delay lines while REC is on. 1 is an infinite loop. |
| Crossfeed | 0 to 1 (0) | Delay 1 and delay 2 feed each other, and delay 3 and delay 4 feed each other. Beware of how it adds up with Feedback. |
| Speed | Half speed, Normal, Double speed (Normal) | Speed of delay lines 1 and 2: ½×, 1× or 2×. |
| Filter | −100 to 100 (0) | From −100 to 0 a low-pass filter, from 0 to 100 a high-pass filter. Needs Filter_On. |
| Double | 0 to 1 (0) | The volume of delay lines 3 and 4. |

### In the settings

| Control | Range (default) | What it does |
| ----- | ----- | ----- |
| REC | on/off (off) | Records the inputs into the delay lines. |
| Reset | momentary (off) | Fades out and clears the delay lines. The fade lasts as long as the Time setting. |
| Reverse | on/off (off) | Plays delay lines 1 and 2 in reverse. |
| RandSpdOn | on/off (off) | Random speed: takes over from the Speed selector and changes the speed at random. |
| RandSpeed | 0.01 to 3 (0.7) | How quickly the random speed changes. |
| Filter_On | on/off (off) | Turns the filter on. |

> [!NOTE] From the code
> Read in the source code:
>
> * **Time** takes effect about half a second after the knob stops moving. Lines 1 to 4 run at 100%, 88%, 42% and 18% of it.
> * **Reverse** only acts while REC is off.
> * The filter acts on what you hear, not on what is kept in the loop.

One point is still open:

> [!WARNING] To check by ear
> **Reverse:** zwabo's manual says delay lines 1 and 2. In the code it reaches all four lines.

## 5. Presets

| Preset | Time | Feedback | Double | Mix | Also on |
| ----- | ----- | ----- | ----- | ----- | ----- |
| SIMPLE 2500 ms | 2500 ms | 1 | 0 | 1 | |
| DOUBLE 4000 ms | 4000 ms | 1 | 1 | 1 | |
| FdBk 0.31 reverse | 5313 ms | 0.31 | 0.49 | 0.5 | Reverse, Filter_On, Crossfeed 0.05 |
| Random 1 rev | 4906 ms | 0.49 | 0.57 | 0.5 | Reverse, random speed |
| 2600 dbl max rev | 2630 ms | 0.49 | 1 | 0.5 | Reverse |

All of them load with REC off: turn REC on to record.

> [!WARNING] To fill
> One sentence per preset on how it sounds.

## 6. Tips

**Play with Reset.** zwabo, in the forum thread: "sometimes it's nice to play randomly with the RESET parameter."

**Randomise it with CV.** In the forum thread, Steve Lawson assigned Reverse and REC to CV sources to randomise them.

> [!WARNING] To check
> Try the CV tip on a unit with this version before keeping it.

## 7. Questions & answers

### How do I clear what is in the delay lines?

Press **Reset** and wait for the duration of Time.

### The Feedback knob does nothing. Why?

REC is off: the loop is then infinite, whatever the knob says. Feedback acts while REC is on.

### Where did Disto and FadeOut go?

This version no longer has them. Reset now fades over the Time setting.

### How much DSP does it use?

About 7% on the MOD Dwarf, measured on a test build at 128 frames. The MOD Duo X and MOD Duo are not tested yet.

## 8. Specifications

| Field | Value |
| ----- | ----- |
| Plugin version | To set |
| Type | Delay |
| Audio | Stereo in, stereo out |
| Platforms | MOD Dwarf, MOD Duo X, MOD Duo |
| Developer | zwabo |
| Built with | Max gen~ |
| License | To set (zwabo: ISC; the code generated by Max has its own licence) |
| Source | [zwaba/COZMICS](https://github.com/zwaba/COZMICS) (zwabo) · [mod-audio/COZMICS](https://github.com/mod-audio/COZMICS) (MOD's fork) · [mod-audio/max-gen-plugins](https://github.com/mod-audio/max-gen-plugins) (MOD's build) |
| Forum | [COZMIC asynchronous delay lines](https://forum.mod.audio/t/cozmic-asynchronous-delay-lines/10801) |
