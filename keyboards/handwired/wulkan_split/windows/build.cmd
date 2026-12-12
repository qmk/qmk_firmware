@echo off
rem Builds bin\KeyboardHelper.exe with the C# compiler that ships with Windows (.NET Framework 4).
cd /d "%~dp0"
if not exist bin mkdir bin
"%WINDIR%\Microsoft.NET\Framework64\v4.0.30319\csc.exe" /nologo /target:winexe /optimize+ ^
  /reference:System.Windows.Forms.dll /reference:System.Drawing.dll ^
  /out:bin\KeyboardHelper.exe KeyboardHelper.cs
