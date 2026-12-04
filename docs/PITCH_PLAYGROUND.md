# SkellyTune Playground — active four-engine lineup

Full build: META, CLASSIC, CRYSTAL, METATUNE 2.5. Portable build: META, CLASSIC, CRYSTAL. TESTTUNE, Regular and OG SkellyTune have no active Playground DSP path or selector item. Shared Mini DSP and causal detector code remain where other products or surviving engines need them. Do not reintroduce retired engines.

CLASSIC and CRYSTAL remain frozen listening references. Stable host slots 2, 3, 4, 6 select the four survivors. Retired slots 0 and 1 map to META, slot 5 maps to CLASSIC; all old host parameter ranges and VST3 identity are retained. The editor exposes four choices. Saved states canonicalize aliases; the offline renderer rejects retired slots. Portable accepts 2, 3, 4. Interactive latency profiles remain unchanged. Legacy profile 0 can have different matched padding when unused engines are removed.

## Reproducibility and release gates

- Snap source pin: skellyruno/skell-snap at 8a4876259ebf30dd100204be1cf9beae2c3b5f03; recover with tools/recover_snap_core.py. Required SnapCore SHA256: ca46212c500efe397968a2ef9869050f26b0ea015b5f462fd8ac99ffb6b3672b.
- MetaTune 2.5 source pin: skellyruno/MetaTuneInspiredvst at 73d759307ce9536e522b2cf78dc1da943afc8f3d. Full combined research binary and corresponding-source package must retain all license notices and AGPL-3.0 terms. No production release from this draft.
- Portable test targets: playground_bank_test, playground_mix_test, playground_attack_test, playground_recovery_test, playground_formant_test. Full Windows targets and owner research artifact are specified in .github/workflows/pitch-playground.yml.
- Windows test includes all four native engines, actual editor smoke, pluginval strictness 5, VST3 identity, real-vocal renders, hash checks for protected reference pairs, and complete corresponding source. FL Studio validation and real Quick4 UI inspection are separate.
- Retune: 0 ms fastest; 100 ms slower. Latency selector requests 0, 1, 2.5, 5 or 10 ms; actual engine minimum and host delay are reported. Formant audition is opt-in and adds no fixed audio transport or host PDC. Its causal envelope warp approximates formant movement; listening verification is required. Graph editing is supported by META; the other three are monitor-only.

## Transfer and retirement pass — 2026-12-04

Before removing TESTTUNE, evaluated its overlap-correlation compensation and harmonic-aware air classification on two archive-labeled dry vocal recordings, with additional compact-grain and sustain trials. Rejected the aggressive native note-confirmation change due to tone and level regressions. TransferAir adjusts only corrected wet high-band energy; no original-pitch waveform injection. META now exports per-sample pitch period for the aligned guard; the native adapter retains its existing block-level pitch telemetry. Bounded stereo-linked overlap gain and headroom protection are retained. The 2.5 ms listening policy uses calibrated META shorter grains and faster intermediate correction (effective speed differs from the knob), and MetaTune 2.5 sustain weighting. All other profiles retain earlier processing except retirement routing. Explicit offline override variables permit reproducible trials, not new host controls.

Final local native comparison against the verified previous source: three recordings (two private dry excerpts using chromatic tuning, existing public benchmark using its fixed scale), four speeds, four surviving engines, 96 renders. At 44.1 kHz requested 2.5 ms host delay is 110 samples. No clips. All 24 protected reference pairs matched byte-for-byte. Native bank regression including 192 kHz, routing, switching and dry latency passed.

| Engine | Median pitch cents before / after | Envelope dB before / after | Level dB before / after | Voiced coverage before / after |
|---|---|---|---|---|
| META | 7.9035 / 7.5368 | .8957 / .7808 | .1799 / .1564 | .9710 / .9745 |
| MetaTune 2.5 | 9.7539 / 9.1609 | .3938 / .4077 | .0825 / .0829 | .9907 / .9904 |
| CLASSIC | 10.1923 / 10.1923 | .2252 / .2252 | .0386 / .0386 | .9910 / .9910 |
| CRYSTAL | 11.9751 / 11.9751 | .6202 / .6202 | .0801 / .0801 | .9614 / .9614 |

Native 2.5 has a slight spectral-envelope regression; continue exploring lower-distortion correction before claiming parity with Classic. These are same-source objective proxies, not blind listening scores. Private audio and per-take reports remain local. No production release or merge. The Windows build, pluginval, real editor inspection and physical DAW audition are separate gates.

The frozen base flags are now 5/0/0/0 (META/CLASSIC/CRYSTAL/METATUNE 2.5). The exact compiled policy includes the transferred techniques. Historical trials remain in Git history.
