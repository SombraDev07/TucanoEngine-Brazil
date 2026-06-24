@echo off
REM Build PDF for Tucano Maxscript Toolbox only

cd /d %~dp0
set PDF_SUBDOC=maxscript_toolbox
sphinx-build -c . -b latex source\tucano-tools\addons\3ds-max\tucano-maxscript-toolbox _build\pdf_maxscript_toolbox
cd _build\pdf_maxscript_toolbox
latexmk -xelatex tucano_maxscript_toolbox.tex
