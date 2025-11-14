@echo off

set "PATH=%~dp0\7zip;%PATH%"

set TOOLCHAIN_FOLDER="%~dp0\Toolchain"
set DOWNLOAD_FOLDER="%TOOLCHAIN_FOLDER%\download"
mkdir %DOWNLOAD_FOLDER%

set ARM_GNU_ARTIFACT_NAME=arm-gnu-toolchain-14.2.rel1-mingw-w64-i686-arm-none-eabi

@REM Downloading GNU ARM embedded toolchain for crosscompiling
echo. & echo Downloading %ARM_GNU_ARTIFACT_NAME% from https://developer.arm.com & echo.
echo %DOWNLOAD_FOLDER%\%ARM_GNU_ARTIFACT_NAME%
curl -L -o %DOWNLOAD_FOLDER%\%ARM_GNU_ARTIFACT_NAME% https://developer.arm.com/-/media/Files/downloads/gnu/14.2.rel1/binrel/arm-gnu-toolchain-14.2.rel1-mingw-w64-i686-arm-none-eabi.zip
echo. & echo Extracting content of %ARM_GNU_ARTIFACT_NAME% & echo.
7za.exe x -o"%TOOLCHAIN_FOLDER%\%ARM_GNU_ARTIFACT_NAME%" %DOWNLOAD_FOLDER%\%ARM_GNU_ARTIFACT_NAME%

@REM Downloading Make to generate Makefiles, used to compile with the GCC compiler
echo. & echo Downloading make-3.81-bin.zip from https://sourceforge.net  & echo.
curl -L -o %DOWNLOAD_FOLDER%\gnuWin32Make.zip https://sourceforge.net/projects/gnuwin32/files/make/3.81/make-3.81-bin.zip/download
echo. & echo Extracting content of gnuWin32Make.zip  & echo.
7za.exe x -o"%TOOLCHAIN_FOLDER%\gnuWin32Make" -y %DOWNLOAD_FOLDER%\gnuWin32Make.zip
echo. & echo Downloading make-3.81-dep.zip from https://sourceforge.net  & echo.
curl -L -o %DOWNLOAD_FOLDER%\gnuWin32Make-dep.zip https://sourceforge.net/projects/gnuwin32/files/make/3.81/make-3.81-dep.zip/download
echo. & echo Extracting content of gnuWin32Make-dep.zip  & echo.
7za.exe x -o"%TOOLCHAIN_FOLDER%\gnuWin32Make" -y %DOWNLOAD_FOLDER%\gnuWin32Make-dep.zip

@REM Downloading Open OCD for programming and debugging purposes
echo. & echo Downloading xpack-openocd-0.11.0-4-win32-x64.zip from https://github.com/xpack-dev-tools/openocd-xpack  & echo.
curl -L -o %DOWNLOAD_FOLDER%\xpack-openocd-0.11.0-4.zip https://github.com/xpack-dev-tools/openocd-xpack/releases/download/v0.11.0-4/xpack-openocd-0.11.0-4-win32-x64.zip
echo. & echo Extracting content of xpack-openocd-0.11.0-4.zip  & echo.
7za.exe x -o"%TOOLCHAIN_FOLDER%" -y %DOWNLOAD_FOLDER%\xpack-openocd-0.11.0-4.zip

echo. & echo Remove downloaded files & echo.
rmdir %DOWNLOAD_FOLDER% /S /Q