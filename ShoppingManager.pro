QT += widgets
CONFIG += c++17 console
CONFIG -= app_bundle
TEMPLATE = app
TARGET = ShoppingManager
SOURCES += main.cpp mainwindow.cpp purchase_delegate.cpp
HEADERS += mainwindow.h purchase_delegate.h
