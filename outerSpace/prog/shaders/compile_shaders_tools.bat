@call ..\..\..\prog\_jBuild\make_tucano_tools_path.cmd
@%TUCANO_CDK_DIR%\dsc2-hlsl11-dev.exe shaders_tools11.blk -q -shaderOn -nodisassembly -commentPP -codeDumpErr -maxVSF 4096 -o ..\..\..\_output\shaders\%BRANCH%\outerSpace-tools~dx11 %*
@if %ERRORLEVEL% NEQ 0 exit /b 1
