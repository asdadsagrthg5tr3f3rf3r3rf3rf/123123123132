# Animation fixes

Use [Animfix-source-changes.zip](./Animfix-source-changes.zip) with the supplied `source.zip`. This repository tracks selected files from different revisions. The changes archive contains just the 14 animation source files and two test files for this revision.

Extract the changes alongside the original `source/` directory, merging the two directories. Keep the original archive as a backup. The expected SHA-256 of the original archive is `2475f0c2936312d73c88acd6447d5015a7c3c0733bacc1463784c3f70ddc42bf`.

## Behavior

- A changed layer or eye angle can refresh a pose at the same simulation time. Repeated identical samples stay idle.
- Render interpolation moves the cached skeleton from the origin used to build it. Repeating the same origin leaves the skeleton in place.
- Bone assembly checks parent order, selected ancestors, local pose data and output bounds before writing. It normalizes scaled quaternions and skips attachment updates on failure.
- Prediction copies own their temporary vector storage. Restoring a backup keeps the live entity pointers and vector header.
- All seven incoming layer fields use the same bounds and alignment checks.

## Verification

Run the following from the merged source directory on Linux with GCC and the address and undefined behavior sanitizers installed.

```sh
sh tests_manual/run_animfix_visual.sh
sh tests_manual/run_history_publication.sh
```

Both passed after applying the archive to a clean copy. The existing animation velocity and defensive timing checks also passed. Windows x86 syntax checks passed for the changed translation units. No DLL was produced and in-game behavior remains unverified.

The wider Linux suite passed nine checks before stopping at `tests_manual/test_real_queue.cpp:150`. The unmodified source reproduced that assertion.

For a visual check, replay a sequence containing a turn, a landing and a pause. Look for an immediate correction when a layer changes at the same simulation time, stable feet during a pause and consistent attachment positions during interpolated movement.
