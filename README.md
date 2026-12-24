# What happened to the branches?

A small experiment in reading compiler output. Start with a [C function](clipping/clip.c) that clips a signed 8-bit value to a ceiling and then floors it at zero. Compile it twice. Can you recognize the original decisions after optimization?

![At O0 two conditions assign the cap and then zero. At O2 the same computation is a signed minimum followed by a signed maximum.](docs/clipping.png)

With a ceiling of 6, this is the integer version of a capped rectified linear activation. For an input of 9, the first comparison lowers the value to 6. The second leaves it there. Both operations fit into one expression, `max(min(x, cap), 0)`.

## Follow one input through both branches

For `clip(9, -2)`, the first assignment changes the input to −2. That change makes the second condition true, even though the original input was positive.

| Step at `-O0` | Value of `x` on entry | Decision |
| --- | ---: | --- |
| Compare with the ceiling | 9 | 9 > −2, so store −2 |
| Compare with zero | −2 | −2 < 0, so store 0 |
| Return | 0 | Return 0 |

In the unoptimized LLVM output, look for `icmp sgt` (signed greater than) and `icmp slt` (signed less than). Between the two, follow the store and subsequent load of `x`. That load explains why the second comparison uses the updated value. In the optimized version, the signed minimum feeds directly into the signed maximum.

## Read the optimized function

Apple Clang 21.0.0 on arm64 produced five basic blocks at `-O0` and one at `-O2`. Here are the three instructions from the optimized LLVM intermediate representation (IR). The inputs `%0` and `%1` hold the value and ceiling.

```llvm
%3 = tail call i8 @llvm.smin.i8(i8 %0, i8 %1)
%4 = tail call i8 @llvm.smax.i8(i8 %3, i8 0)
ret i8 %4
```

The temporary names show **single assignment**. The first instruction defines `%3`. The second reads it and defines a new value, `%4`. Following those two values recovers both decisions from the source.

| Input | Ceiling | After signed minimum | Returned value |
| ---: | ---: | ---: | ---: |
| −3 | 6 | −3 | 0 |
| 4 | 6 | 4 | 4 |
| 9 | 6 | 6 | 6 |
| 9 | −2 | −2 | 0 |

The last row explains why order matters. The [function contract](clipping/clip.h) defines a negative ceiling as zero output. Applying the floor first would return −2 in that example.

## Reproduce the experiment

With Clang and Make installed, run these commands from the repository root.

```sh
make test
make ir
```

The [test](clipping/test_clip.c) checks each build against a separate reference calculation for **65,536 pairs**, covering all 256 signed byte values for each argument. Compare `build/clip-O0.ll` and `build/clip-O2.ll` to see how your compiler represents the same function. The exact instructions can vary by target and compiler version.

## Background

This independent example revisits basic blocks and static single assignment from CSC 6580, Advanced Reverse Engineering. The original course archive remains separate from the build.
