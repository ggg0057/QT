@echo off
rem Set up the current shell only. No registry or global PATH changes.
set "QT_UCRT=D:\MankalaDev\msys64\ucrt64"
set "PATH=%QT_UCRT%\bin;%QT_UCRT%\share\qt6\bin;%PATH%"
set "QT_PLUGIN_PATH=%QT_UCRT%\share\qt6\plugins"
set "QML_IMPORT_PATH=%QT_UCRT%\share\qt6\qml"
set "XDG_DATA_DIRS=%QT_UCRT%\share"
