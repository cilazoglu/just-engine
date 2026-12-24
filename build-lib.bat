@echo off
SETLOCAL

set COMMAND=%1

set SRC_DIR=src
set INTROSPECT_SRC_DIR=introspect
set BUILD_DIR=target
set LIB_DIR=justengine

@REM call'ed sub batch files inherit variables
:loop
if NOT "%1"=="" (
    if "%1"=="--gen-introspect" (
        SET ARG_WITH_INTROSPECT=true
        SHIFT
    ) else if "%1"=="--clean" (
        SET IS_CLEAN=true
    )
    SHIFT
    goto :loop
)

if defined IS_CLEAN (
    @echo on
    @rmdir /s /q %LIB_DIR% >nul 2>&1
    mingw32-make -f Makefile clean
    @echo off
)

@echo on
mingw32-make -j16 -f Makefile
@echo off

mkdir %LIB_DIR%             >nul 2>&1
mkdir %LIB_DIR%\include     >nul 2>&1
mkdir %LIB_DIR%\lib         >nul 2>&1
mkdir %LIB_DIR%\bin         >nul 2>&1
mkdir %LIB_DIR%\conf        >nul 2>&1

mkdir %LIB_DIR%\include\openssl     >nul 2>&1
mkdir %LIB_DIR%\lib\openssl         >nul 2>&1
mkdir %LIB_DIR%\conf\openssl        >nul 2>&1
echo A | xcopy /s /e /q vendor\openssl-3.5.0\include %LIB_DIR%\include\openssl      >nul 2>&1
echo A | xcopy /s /e /q vendor\openssl-3.5.0\lib64\dynamic %LIB_DIR%\lib\openssl    >nul 2>&1
echo A | xcopy /q vendor\openssl-3.5.0\bin\*.dll %LIB_DIR%\bin\                     >nul 2>&1
"vendor/openssl-3.5.0/bin/openssl.exe" fipsinstall -module "./justengine/bin/fips.dll" -out "./justengine/conf/openssl/fipsmodule.cnf" -provider_name fips

mkdir %LIB_DIR%\include\curl    >nul 2>&1
mkdir %LIB_DIR%\lib\curl        >nul 2>&1
echo A | xcopy /s /e /q vendor\curl-8.16.0\include %LIB_DIR%\include\curl   >nul 2>&1
echo A | xcopy /s /e /q vendor\curl-8.16.0\lib %LIB_DIR%\lib\curl           >nul 2>&1
echo A | xcopy /q vendor\curl-8.16.0\bin\*.dll %LIB_DIR%\bin\               >nul 2>&1

mkdir %LIB_DIR%\include\raylib      >nul 2>&1
mkdir %LIB_DIR%\lib\raylib          >nul 2>&1
echo A | xcopy /s /e vendor\raylib-5.0\include %LIB_DIR%\include\raylib     >nul 2>&1
echo A | xcopy /q vendor\raylib-5.0\lib\libraylib.a %LIB_DIR%\lib\raylib\   >nul 2>&1

mkdir %LIB_DIR%\include\clay    >nul 2>&1
echo A | xcopy /s /e /q vendor\clay-0.14\include %LIB_DIR%\include\clay     >nul 2>&1

mkdir %LIB_DIR%\include\raycimgui  >nul 2>&1
mkdir %LIB_DIR%\lib\raycimgui        >nul 2>&1
echo A | xcopy /s /e /q vendor\raycimgui-1.92.1-docking\include %LIB_DIR%\include\raycimgui   >nul 2>&1
echo A | xcopy /s /e /q vendor\raycimgui-1.92.1-docking\lib %LIB_DIR%\lib\raycimgui           >nul 2>&1
echo A | xcopy /q vendor\raycimgui-1.92.1-docking\bin\*.dll %LIB_DIR%\bin\                 >nul 2>&1

@REM TODO: find better approach, ex: separate rlcimgui
@REM mkdir %LIB_DIR%\include\extras  >nul 2>&1
@REM echo A | xcopy /s /e /q src\ui\extras %LIB_DIR%\include\extras   >nul 2>&1

echo A | xcopy /q justengine.h %LIB_DIR%\include\               >nul 2>&1
echo A | xcopy /q %BUILD_DIR%\libjustengine.a %LIB_DIR%\lib\    >nul 2>&1

@REM Build Introspect

@echo on
call build %INTROSPECT_SRC_DIR%/main.c --out %LIB_DIR%/bin/introspect.exe
@echo off

echo [ARG_WITH_INTROSPECT=%ARG_WITH_INTROSPECT%]

@echo on
if defined ARG_WITH_INTROSPECT (
    set INCLUDE=-Ivendor/openssl-3.5.0/include -Ivendor/curl-8.16.0/include -Ivendor/raylib-5.0/include -Ivendor/clay-0.14/include -Ivendor/raycimgui-1.92.1-docking/include -Isrc
	call run "%LIB_DIR%/bin/introspect.exe" %SRC_DIR% . justengine --gen-db -Ivendor/openssl-3.5.0/include -Ivendor/curl-8.16.0/include -Ivendor/raylib-5.0/include -Ivendor/clay-0.14/include -Ivendor/raycimgui-1.92.1-docking/include -Isrc
)

@echo off
echo A | xcopy /q introspect_gen__justengine.h %LIB_DIR%\include\   >nul 2>&1
echo A | xcopy /q introspect_gen__justengine.db %LIB_DIR%\conf\     >nul 2>&1

call build introspect_gen__justengine.c --compile --out introspect_gen__justengine.o
@REM ar -rcs libjustintrospect.a introspect_gen__justengine.o
ar -rcs %LIB_DIR%\lib\libjustengine.a introspect_gen__justengine.o
del introspect_gen__justengine.o

ENDLOCAL