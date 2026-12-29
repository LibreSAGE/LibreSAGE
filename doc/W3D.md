# W3D file format

W3D (Westwood 3D) stores the models, skeletons and animations of the SAGE games. The format is older than SAGE: Generals inherited it from Renegade, and the Battle for Middle-earth games extended it.

This document covers the container, the version numbers, and which game added what. The structures up to Zero Hour are in [w3d_file.h](../Common/Libraries/Source/WWVegas/WW3D2/w3d_file.h) and, for chunks from before 1998, [w3d_obsolete.h](../Common/Libraries/Source/WWVegas/WW3D2/w3d_obsolete.h). The Battle for Middle-earth (BFME) additions are in neither, so their layouts are given here.

- [How the history was determined](#how-the-history-was-determined)
- [Container](#container)
- [What each game added](#what-each-game-added)
- [Version numbers](#version-numbers)
- [Chunks per game](#chunks-per-game)
- [Layouts of the BFME additions](#layouts-of-the-bfme-additions)
- [Pitfalls](#pitfalls)
- [Support in this repository](#support-in-this-repository)

## How the history was determined

- **Renegade, Generals, Zero Hour:** the `w3d_file.h` that EA released for each game.
- **BFME, BFME II, The Rise of the Witch-king (ROTWK):** every W3D file in the `.big` archives of an installed copy. No source code was released for these games.

"Added by" means the first game whose header defines the feature or, for the BFME games, whose archives contain it. An engine may support features that none of its files use.

| | Generals | Zero Hour | BFME | BFME II | ROTWK |
|---|---|---|---|---|---|
| W3D files examined | 4562 | 4438 | 5935 | 12798 | 1966 |

The expansions' archives hold only their own files. ROTWK also loads the BFME II archives, so a reader for ROTWK needs every BFME II feature too. About 25 of the files are damaged or cut off, so a reader must check sizes.

The BFME II and ROTWK copies include patch archives (`_patch101.big` and `_patch103.big`, and `_patch201*.big`).

## Container

A W3D file has no file header, magic number or index. It is a sequence of chunks, all little-endian:

| Type | Field | Meaning |
|---|---|---|
| `uint32` | `ChunkType` | Chunk ID |
| `uint32` | `ChunkSize` | Bits 0-30: size of the content without this header. Bit 31: the content is itself a sequence of chunks |
| | content | Data or chunks, never both |

There is no padding between chunks. A reader can skip any chunk it does not know, which is how the format grew without a global version.

Typical top-level chunks of a model:

```text
HIERARCHY              skeleton: the pivots (bones)
MESH                   one per mesh
BOX                    collision box
HLOD                   connects meshes and boxes to the pivots, per level of detail
```

Animations are `ANIMATION` or `COMPRESSED_ANIMATION` chunks, often in a file of their own. They name the hierarchy they belong to.

## What each game added

### Before Generals (Renegade engine)

Generals started with nearly the whole format: meshes with multi-pass materials, hierarchies, raw and compressed animations, HLODs, aggregates, emitters, dazzles, lights and prelit materials. The comment at the top of `w3d_file.h` has the history from 1997 to 2001:

| Mesh version | Change |
|---|---|
| 1.0 | Vertices, normals, texture coordinates, materials, triangles |
| 2.0 | Vertex influences (skinning), vertex colors, damage chunks, second material format |
| 3.0 (March 1998) | Third material format; hierarchies always have a root pivot; mesh types |
| 4.x (from October 1998) | Vertex material, texture and shader became separate; several passes per mesh, two texture stages per pass |
| 4.1 | Geometry type moved into bits 16-23 of `Attributes` |
| 4.2 | Prelit material flags |

### Generals

No new chunk types. Its header is an older snapshot than the one released with Renegade: it lacks `EMITTER_BLUR_TIME_KEYFRAMES`.

### Zero Hour

- `EMITTER_BLUR_TIME_KEYFRAMES` (0x50C, already in Renegade) and `EMITTER_EXTRA_INFO` (0x50D).
- `SHDMESH` (0xB00) and its sub-chunks: meshes for the "scaleable shader system". No Zero Hour file uses them.
- Mapper types `GRID_WS_CLASSIC_ENV` (0x13) and `GRID_WS_ENVIRONMENT` (0x14).
- Shader values: primary gradients `BUMPENVMAPLUMINANCE` and `MODULATE2X`; detail color functions `ADDSIGNED`, `ADDSIGNED2X`, `SCALE2X` and `MODALPHAADDCOLOR`.
- Meshes ship with a precomputed culling tree (`AABTREE`, 0x90). The Generals header already defines it, but no Generals file has one.

### BFME

- **Skinning with two bones per vertex**, in formerly unused bytes of [`VERTEX_INFLUENCES`](#vertex_influences-0x0e-with-two-bones).
- **[`VERTICES_2` and `VERTEX_NORMALS_2`](#vertices_2-0xc00-and-vertex_normals_2-0xc01)** (0xC00, 0xC01) for those meshes.
- First files with aggregate arrays in an HLOD (0x705), camera-oriented meshes (geometry type 6), compressed visibility channels (0x283), mesh user text (0x0C), and the `MODULATE2X`, `SCALE2X` and `MODALPHAADDCOLOR` shader values.
- Compressed animations became the norm: 2541 files, against 129 with raw ones.
- Hierarchy version 5.0 in 13 files, with the same layout as 4.1.
- Three files with `SHDMESH`, the only use of these chunks (BFME II ships three as well).

### BFME II

- **[FX shader materials](#fx-shader-materials-0x50-to-0x53-0x3f)** (0x50 to 0x53, 0x3F): a mesh names an `.fx` effect file and its constants instead of using vertex materials and fixed shaders.
- **[Tangent space per vertex](#tangent-space-0x60-0x61)** (0x60, 0x61) for normal mapping.
- **Mesh version 5.0.** All meshes with FX shaders have it. The header has the same 116 bytes as in 4.2.
- **[Motion channels](#motion-channel-0x284)** (0x284) and compressed animation version 1.0: smaller keys, and the compression is chosen per channel.

### ROTWK

No new chunks or versions. Its own files are more uniform than those of BFME II:

- Every mesh is version 5.0.
- No animation uses the motion channel (0x284); they are raw (4.1) or compressed 0.1. The BFME II files that ROTWK loads do use it.

## Version numbers

There is no version for the whole file. Each major chunk starts with a header chunk whose first field is a `uint32` version: major in the upper 16 bits, minor in the lower 16 (`W3D_MAKE_VERSION`).

Number of files per version:

| Header chunk | Version | Generals | Zero Hour | BFME | BFME II | ROTWK |
|---|---|---|---|---|---|---|
| `MESH_HEADER3` | 4.2 | 3796 | 3973 | 3543 | 3010 | - |
| | 5.0 | - | - | - | 3997 | 934 |
| `HIERARCHY_HEADER` | 4.1 | 3187 | 3386 | 2070 | 4128 | 570 |
| | 5.0 | - | - | 13 | 13 | - |
| `ANIMATION_HEADER` | 4.1 | 2234 | 1883 | 129 | 745 | 623 |
| `COMPRESSED_ANIMATION_HEADER` | 0.1 | 17 | 4 | 2541 | 1505 | 314 |
| | 1.0 | - | - | - | 3913 | - |
| `HLOD_HEADER` | 1.0 | 3195 | 3402 | 2419 | 5216 | 874 |
| `EMITTER_HEADER` | 2.0 | 1 | 2 | 4 | 4 | - |

Many BFME II files are unchanged files from BFME, which explains the old versions there.

`w3d_file.h` defines more versions that no examined file uses: morph animation 0.1, HModel 4.2, collection 4.2, light 1.0, aggregate 1.3, sound object 1.0.

## Chunks per game

Number of files that contain each chunk. Indentation shows nesting. Names have the prefix `W3D_CHUNK_` in the source. **Bold** marks the BFME additions, which have no name in EA's headers; the names here are descriptive.

| ID | Chunk | Generals | Zero Hour | BFME | BFME II | ROTWK |
|---|---|---|---|---|---|---|
| 0x000 | `MESH` | 3796 | 3973 | 3543 | 7007 | 934 |
| 0x002 | - `VERTICES` | 3796 | 3973 | 3543 | 7007 | 934 |
| 0x003 | - `VERTEX_NORMALS` | 3796 | 3973 | 3543 | 7006 | 934 |
| 0x00C | - `MESH_USER_TEXT` | - | - | 568 | 1371 | 208 |
| 0x00E | - `VERTEX_INFLUENCES` | 60 | 35 | 501 | 1422 | 350 |
| 0x01F | - `MESH_HEADER3` | 3796 | 3973 | 3543 | 7007 | 934 |
| 0x020 | - `TRIANGLES` | 3796 | 3973 | 3543 | 7006 | 934 |
| 0x022 | - `VERTEX_SHADE_INDICES` | 3796 | 3973 | 3543 | 7006 | 934 |
| 0x028 | - `MATERIAL_INFO` | 3796 | 3973 | 3543 | 7006 | 934 |
| 0x029 | - `SHADERS` | 3796 | 3973 | 3543 | 5384 | 350 |
| 0x02A | - `VERTEX_MATERIALS` | 3796 | 3973 | 3543 | 5384 | 350 |
| 0x02E | - - `VERTEX_MAPPER_ARGS0` | 30 | 62 | 502 | 908 | 93 |
| 0x02F | - - `VERTEX_MAPPER_ARGS1` | - | 35 | 436 | 749 | 77 |
| 0x030 | - `TEXTURES` | 3793 | 3962 | 3523 | 5163 | 334 |
| 0x038 | - `MATERIAL_PASS` | 3796 | 3973 | 3543 | 7006 | 934 |
| 0x03B | - - `DCG` (vertex color) | 12 | 236 | 1522 | 2361 | 48 |
| 0x03F | - - **FX shader IDs** | - | - | - | 2408 | 696 |
| 0x048 | - - `TEXTURE_STAGE` | 3793 | 3962 | 3523 | 5163 | 334 |
| 0x04A | - - - `STAGE_TEXCOORDS` | 3792 | 3961 | 3523 | 5163 | 334 |
| 0x04A | - - **`STAGE_TEXCOORDS` directly in the pass** | - | - | - | 2344 | 696 |
| 0x050 | - **FX shaders** | - | - | - | 2408 | 696 |
| 0x060 | - **Tangents** | - | - | - | 2299 | 658 |
| 0x061 | - **Binormals** | - | - | - | 2299 | 658 |
| 0x080 | - `PS2_SHADERS` | 1 | 3 | - | - | - |
| 0x090 | - `AABTREE` | - | 219 | 2751 | 4751 | 458 |
| 0xC00 | - **Vertices 2** | - | - | 304 | 770 | 147 |
| 0xC01 | - **Vertex normals 2** | - | - | 304 | 770 | 147 |
| 0x100 | `HIERARCHY` | 3187 | 3386 | 2083 | 4141 | 570 |
| 0x200 | `ANIMATION` | 2234 | 1883 | 129 | 745 | 623 |
| 0x202 | - `ANIMATION_CHANNEL` | 2180 | 1778 | 111 | 716 | 608 |
| 0x203 | - `BIT_CHANNEL` | 119 | 84 | 24 | 73 | 7 |
| 0x280 | `COMPRESSED_ANIMATION` | 17 | 4 | 2541 | 5418 | 314 |
| 0x282 | - `COMPRESSED_ANIMATION_CHANNEL` | 17 | 4 | 2521 | 1488 | 313 |
| 0x283 | - `COMPRESSED_BIT_CHANNEL` | - | - | 673 | 1351 | 2 |
| 0x284 | - **Motion channel** | - | - | - | 3898 | - |
| 0x500 | `EMITTER` | 1 | 2 | 4 | 4 | - |
| 0x700 | `HLOD` | 3195 | 3402 | 2419 | 5216 | 874 |
| 0x705 | - `HLOD_AGGREGATE_ARRAY` | - | - | 54 | 24 | - |
| 0x740 | `BOX` | 187 | 55 | 461 | 706 | 105 |
| 0xB00 | `SHDMESH` | - | - | 3 | 3 | - |

Defined in `w3d_file.h`, but in none of the files: `PRELIT_*`, `DEFORM`, `MORPH_ANIMATION`, `HMODEL`, `LODMODEL`, `COLLECTION`, `POINTS`, `LIGHT`, `AGGREGATE`, `SPHERE`, `RING`, `NULL_OBJECT`, `LIGHTSCAPE`, `DAZZLE` and `SOUNDROBJ`.

## Layouts of the BFME additions

These come from the shipped files. Some of the names follow [OpenSAGE](https://github.com/OpenSAGE/OpenSAGE).

### `VERTEX_INFLUENCES` (0x0E) with two bones

One entry of 8 bytes per vertex. EA's `W3dVertInfStruct` has a bone index and six bytes of padding; since BFME the padding is in use:

| Type | Field | Generals, Zero Hour | Since BFME |
|---|---|---|---|
| `uint16` | Bone 0 | Pivot index | Pivot index |
| `uint16` | Bone 1 | 0 | Second pivot index |
| `uint16` | Weight 0 | 0 | Percent |
| `uint16` | Weight 1 | 0 | Percent |

The weights always add up to 100, or both are 0. In that case bone 0 has the full weight, as in the old files.

### `VERTICES_2` (0xC00) and `VERTEX_NORMALS_2` (0xC01)

Arrays of `W3dVectorStruct`, one entry per vertex of the mesh. They hold the vertex for the second bone. Vertices of a W3D skin are stored relative to their bone, so a vertex with two bones needs two positions and two normals.

### FX shader materials (0x50 to 0x53, 0x3F)

```text
MESH
  0x50 FX shaders
    0x51 FX shader                one per material
      0x52 FX shader info
      0x53 FX shader constant     any number
  MATERIAL_PASS
    0x3F FX shader IDs            uint32, one for the pass or one per triangle
    STAGE_TEXCOORDS               directly in the pass, without TEXTURE_STAGE
```

A mesh with these chunks has no `SHADERS`, `VERTEX_MATERIALS` or `TEXTURES`; textures are constants of the shader.

FX shader info (0x52), 37 bytes:

| Type | Field |
|---|---|
| `uint8` | Version, always 1 |
| `char[32]` | Name of the effect file, e.g. `NormalMapped.fx` |
| `uint8` | Technique |
| `uint8[3]` | Padding |

FX shader constant (0x53):

| Type | Field |
|---|---|
| `uint32` | Type of the value |
| `uint32` | Length of the name, including the terminating zero |
| `char[]` | Name, e.g. `DiffuseTexture` |
| | Value |

| Type | Value |
|---|---|
| 1 | Texture: `uint32` length, then a zero-terminated file name |
| 2, 3, 4, 5 | 1, 2, 3 or 4 `float32` |
| 6 | `int32` |
| 7 | `uint8`, boolean |

Files that use each effect:

| Effect | BFME II | ROTWK |
|---|---|---|
| `NormalMapped.fx` | 2310 | 692 |
| `WaterShader.fx` | 66 | 1 |
| `Simple.fx` | 31 | 4 |
| `Default.fx` | 1 | - |
| `DefaultW3D.fx` | 1 | - |

### Tangent space (0x60, 0x61)

Two arrays of `W3dVectorStruct`, one entry per vertex. The usual names are misleading. Compared with the directions computed from positions and texture coordinates:

| Chunk | Usual name | Content |
|---|---|---|
| 0x60 | Tangents | The negated binormal, `-dP/dv` |
| 0x61 | Binormals | The tangent, `+dP/du` |

### Motion channel (0x284)

Only in compressed animations of version 1.0. In these, `COMPRESSED_ANIMATION_CHANNEL` (0x282) does not occur, and the `Flavor` in the animation header does not describe the channels: each one has its own.

| Type | Field |
|---|---|
| `uint8` | Always 0 |
| `uint8` | Flavor: 0 time-coded, 1 adaptive delta with 4 bits, 2 adaptive delta with 8 bits |
| `uint8` | Vector length: 1, or 4 for a quaternion |
| `uint8` | Channel type: 0 X, 1 Y, 2 Z, 6 quaternion, or 15 |
| `uint16` | Number of keys (flavor 0) or frames |
| `uint16` | Pivot |

Data of flavor 0:

1. `uint16` time code per key. Bit 15 is a flag; it corresponds to bit 31 in the time codes of 0x282.
2. Padding to a multiple of 4 bytes.
3. The values as `float32`, one vector per key.

Data of flavors 1 and 2:

1. `float32` scale.
2. The first value, one `float32` per component.
3. For every 16 frames (rounded up), one block per component: a `uint8` index into a filter table, then 16 deltas (8 bytes with 4 bits each, 16 bytes with 8 bits each).

Channel type 15 is not in EA's header. It has one component, occurs since BFME also in raw channels, and its meaning has not been determined here.

## Pitfalls

- **Texture coordinates occur in two places** since BFME II: in `TEXTURE_STAGE`, or directly in `MATERIAL_PASS`. A reader that knows only the first loads FX meshes without texture coordinates.
- **V points up.** The engine loads texture coordinates as `1 - V`.
- **IDs in a pass** (vertex material, shader, texture, FX shader) are either one `uint32` for the whole pass or one per vertex or triangle. Only the size of the chunk tells which.
- **Raw animation channels can be longer than their frames.** An exporter bug wrote too much data; see the comment in [motchan.cpp](../Common/Libraries/Source/WWVegas/WW3D2/motchan.cpp). Read `(LastFrame - FirstFrame + 1) * VectorLen` values and skip the rest.
- **New vertex channel bits.** `VertexChannels` in mesh headers since BFME II uses 0x20 and 0x40. They probably stand for the two tangent space chunks.

## Support in this repository

The engine here reads what Generals and Zero Hour need. From reading the code (not tested with BFME files):

- Unknown chunks inside a mesh and unknown top-level chunks are skipped.
- Mesh version 5.0 is accepted: the loader only checks for minimum versions.
- `read_vertex_influences` uses only the first bone.
- FX shaders, the tangent space, the second vertices and motion channels are ignored. FX meshes therefore have no material, and animations of version 1.0 do not move.
