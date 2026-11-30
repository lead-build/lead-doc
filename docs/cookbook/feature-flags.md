# Feature Flags

Build variants of the same application with optional features enabled, selecting sources and C defines per feature.

**When to use:** When parts of the application or its libraries are optional, and each target enables a different set of them, such as a minimal and a full build.

## Example

```pbb
--8<-- "examples/cookbook/feature-flags/main.pbb"
```

## How It Works

This builds on [Multiple Targets](multiple-targets.md). Both targets merge the same modules, `my_app`, and differ only in the list of enabled features:

1. **Features are a list in the configuration** — `lib.lang.config.features [ "feat_a", "feat_b" ]` adds to `config.features`. Lists from several modules are concatenated. The `basic` target sets none, so its list is empty
2. **`config.has_feature` checks the list** — `self.config.has_feature "feat_a"` is true when `feat_a` is in `config.features` of the resolved build
3. **`c.feature_defines` maps features to C defines** — An object from feature name to define name, merged with `//`, so several modules can add their own. For each enabled feature, the default `c.defines` gets `<define> = 1`, which is passed to the compiler as `-D<define>=1`. The C code checks it with `#if HAS_FEAT_A`
4. **`lib.gate_features` includes a module for a list of features** — `lib.gate_features [ "feat_a" ] mod` includes `mod` when at least one of the listed features is enabled. An empty list never includes the module
5. **`lib.gate` covers other conditions** — `lib.gate_features` includes a module on any of the features. A module that needs all of them uses `lib.gate` with a condition on `has_feature`, as the module for `src/feat_a_b.c` does for `feat_a` and `feat_b`

The conditions are evaluated on the resolved build, the same way as the architecture in [Cross Compilation](cross-compilation.md#selecting-modules-by-architecture). The features list passed to `lib.build` decides which modules are included, no matter where in the tree they are gated.

Each build compiles only the sources for its features, and only the `full` build gets the defines:

```ninja
rule gcc_c_o_MMD
  command = gcc -c -o ${out} -MMD -MF ${out}.d ${in} -Isrc -Ilib/codec/src
rule gcc_c_o_MMD1
  command = gcc -c -o ${out} -MMD -MF ${out}.d ${in} -DHAS_FEAT_A=1 -DHAS_FEAT_B=1 -Isrc -Ilib/codec/src
build build/my_app_basic/src/main.o: gcc_c_o_MMD src/main.c
build build/my_app_full/lib/codec/src/codec_b.o: gcc_c_o_MMD1 lib/codec/src/codec_b.c
build build/my_app_full/lib/codec/src/codec_common.o: gcc_c_o_MMD1 lib/codec/src/codec_common.c
build build/my_app_full/src/feat_a.o: gcc_c_o_MMD1 src/feat_a.c
build build/my_app_full/src/feat_a_b.o: gcc_c_o_MMD1 src/feat_a_b.c
build build/my_app_full/src/main.o: gcc_c_o_MMD1 src/main.c
build out/my_app_basic: gcc_o build/my_app_basic/src/main.o
build out/my_app_full: gcc_o build/my_app_full/src/main.o build/my_app_full/src/feat_a.o build/my_app_full/src/feat_a_b.o build/my_app_full/lib/codec/src/codec_common.o build/my_app_full/lib/codec/src/codec_b.o
```

`feat_c` is not enabled in either target, so `codec_c.c` is not compiled, and `HAS_FEAT_C` is not defined.

## Gating Features in a Library

The codec library has two encodings, one for `feat_b` and one for `feat_c`, and a common part that both use. The library selects its parts by itself, with one gated module per part:

**lib/codec/codec.pbb:**
```pbb
--8<-- "examples/cookbook/feature-flags/lib/codec/codec.pbb"
```

The common part is listed with both features, so it is included when at least one of them is enabled. The include path is not gated, so the header is available in every build.

The application includes the library and merges it into `my_app` without knowing about its parts. Enabling `feat_c` in a target adds `codec_c.c` and `HAS_FEAT_C`, with no change to the rest of `main.pbb`.

## Source Files

The application checks the defines before calling into each feature:

**src/main.c:**
```c
--8<-- "examples/cookbook/feature-flags/src/main.c"
```

Each feature source prints one line, and the common part of the codec computes a checksum. The complete project is available in the [lead-doc](https://github.com/lead-build/lead-doc) repository, under `examples/cookbook/feature-flags`.

## Running the Build

Generate the build, and build each target through its alias:

```bash
pb
ninja basic
ninja full
```

You'll get two executables. `out/my_app_basic` prints only `my_app`, and `out/my_app_full` prints a line for each enabled feature:

```
my_app
feat_a: on
feat_b: checksum 98
feat_a + feat_b: checksum 195
```

## See Also

- [Multiple Targets with Different Configurations](multiple-targets.md) — The basis for this pattern
- [Cross Compilation](cross-compilation.md) — Gating modules on the architecture instead of features
- [Splitting Your Code Into Libraries](splitting-into-libraries.md) — The structure of a library such as `codec`, and how it is included
