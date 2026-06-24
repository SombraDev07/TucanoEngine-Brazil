@call ..\..\..\prog\_jBuild\make_tucano_tools_path.cmd
@%TUCANO_CDK_DIR%\dsc2-spirv-dev.exe .\shaders_spirv.blk -q -shaderOn -nodisassembly -commentPP -codeDumpErr -maxVSF 4096 -o ..\..\..\_output\shaders\%BRANCH%\outerSpace-game~spirv %*
@if %ERRORLEVEL% NEQ 0 exit /b 1
