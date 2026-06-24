# TucanoMat

## Overview

TucanoMat is essentially a collection of shaders for 3ds Max. To access it,
open the Material Editor (preferably using the Slate Material Editor),
navigate to the **General** tab, and you should see two materials listed under
Tucano Tucanorat Material.

```{note}
If you don't see TucanoMat listed, press `F10` and switch the **Renderer**
field to **Scanline Renderer**.
```

<img src="_images/tucanomat_01.png" alt="" align="center" width="50em">

There are two versions available because the original was TucanoMat1 (often just
called TucanoMat), where shader names (class names) and their parameters had to
be manually entered. Even now, some shaders have not been migrated to TucanoMat2
and thus still open in TucanoMat1, with all parameters defined via scripts. This
can be cumbersome since 3ds Max's interface limits the shader parameter display
area to just a few lines.

<img src="_images/tucanomat_02.png" alt="" align="center" width="33em">

TucanoMat2 was likely developed to address these usability issues, allowing you
to set all parameters using a mouse-friendly interface.

**Shader:**

<img src="_images/tucanomat_03.png" alt="" align="center" width="33em">

**Additional parameters:**

<img src="_images/tucanomat_05.png" alt="" align="center" width="33em">

## Configuring TucanoMat Shaders

Since TucanoMat1 does not use any preset parameters (everything is manually
scripted), there’s no need for additional configuration. However, TucanoMat2
requires that shaders and their parameters be added to the `tucanoShaders.cfg`
files for them to appear in 3ds Max.

These configuration files can be found at:

```text
.../tucano_cdk/windows-x86_64/plugins-3dsMax/
```

### General Configuration Parameters

To configure shaders, open the `tucanoShaders.cfg` file in any text editor.

#### Texture Slot Names

**Parameters:**

```text
[_settings]
tex1_name="diffuse"
tex2_name="CUBE environment"
tex3_name="normalmap"
tex4_name="parallax (height field)"
tex5_name="glossmap (specular mask+shininess)"
tex6_name="emission tex (unsupported!)"
tex7_name="lightmap"
tex8_name="detail tex"
```

Control the following:

<img src="_images/tucanomat_05.png" alt="" align="center" width="33em">

#### Global Parameters

These parameters apply to all shaders. While they might not work everywhere, you
can set them in any shader. If a shader doesn't have its own specific
parameters, only the global ones will be used.

**Parameters:**

```text
[_global_params]
lighting=enum(none lightmap vltmap)
real_two_sided=enum(yes no)
scene_emission=real optional
emission=real optional
relief=real optional
atest=text optional
reflection_multiplier=int optional
```

Control the following:

<img src="_images/tucanomat_06.png" alt="" align="center" width="50em">

Pay close attention to how different parameter types are displayed and processed
in the 3ds Max interface:

- `enum(none lightmap vltmap)`: enumerations appear as "radio buttons".
- `enum(yes no)`: boolean options appear as checkboxes.
- `real optional`: a "real number" allows you to specify any numerical value.

  ```{note}
  3ds Max does not export zero values unless you manually enter them. If you
  add a new parameter (which defaults to `0`) and don't replace it with your own
  zero, the parameter will not be exported.
  ```

- `text optional`: string type, typically used when a parameter requires
  multiple components (e.g., `(1,1,1,1)`).
- `int optional`: integer type, ranging from negative to positive infinity.

### Shader-Specific Parameters

Next, you'll find parameters specific to each shader. These are defined
similarly to the global ones, using the same types of variables.

```text
[rendinst_perlin_layered]     // Shader name
invert_heights=text optional  // Parameters
mask_gamma=text optional
paint_details=text optional

micro_detail_layer=real optional
micro_detail_layer_v_scale=real optional
micro_detail_layer_uv_scale=real optional

// War Thunder parameters
blend_normals=text optional
details_tile=text optional
```

### Procedural Parameter Update

The `tucanoShaders.cfg` file can now be updated using the tool located at
`.../tools/util/tucanoShadersCfgGenerator-dev.exe`.

This tool performs the following steps:

1. **Reads the Parent `tucanoShaders.cfg`:** the tool begins by loading the
   parent `tucanoShaders.cfg` file, which serves as the base for updating shader
   parameters.
2. **Reads the Target `tucanoShaders.cfg`:** it then loads the target
   `tucanoShaders.cfg`, where the final parameters and shaders will be saved.
   Usually, this is the same file as the parent, since there are no other shader
   config files to reference.
3. **Loads Shader Dumps:** the tool reads a list of shader binaries, either from
   tool-specific shaders (`tools.ps50.shdump.bin`) or game shaders
   (`game.ps50.shdump.bin`). Given the variety of projects, shaders differ
   between them, so you can specify multiple binaries from different projects to
   consolidate their parameters into a single `tucanoShaders.cfg`.
4. **Extracts Shaders and Parameters:** the tool extracts all shaders and their
   parameters from the shader binaries.
5. **Merges Parameters:** it merges these extracted parameters into the parent
   `tucanoShaders.cfg`, maintaining the structure by only adding new parameters
   and removing outdated ones.
6. **Writes the Final `tucanoShaders.cfg`:** the tool then saves the updated
   configuration to the target `tucanoShaders.cfg`.

The tool is run through the command line with the following syntax:

```text
tucanoShadersCfgGenerator-dev.exe [parent tucanoShaders.cfg] [target tucanoShaders.cfg] [shader binary 1 (.ps50.shdump.bin)] [shader binary 2 (.ps50.shdump.bin)] ... [shader binary N (.ps50.shdump.bin)]
```

```{important}
- **Exercise Caution**. The tool should not be fully trusted due to frequent
  changes in the shader environment. After each update, always perform a `diff`
  comparison with the current version and carefully review any differences.
- **Potential Issues**. The tool may occasionally omit certain parameters or
  fail to locate shaders that you know exist.
```


