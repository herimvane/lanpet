cmake_minimum_required(VERSION 3.13)   # UOS V20 ships CMake 3.13
project(lanpet VERSION 1.3.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Builds against Qt 5 (Windows / UOS, Qt >= 5.11) or Qt 6 (macOS on Apple silicon).
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

add_executable(lanpet WIN32 MACOSX_BUNDLE
    src/main.cpp
    src/Autostart.cpp
    src/Autostart.h
    src/Broadcast.cpp
    src/Broadcast.h
    src/Courier.cpp
    src/Courier.h
    src/Crypto.cpp
    src/Crypto.h
    src/Diagnose.cpp
    src/Diagnose.h
    src/FileTransfer.cpp
    src/FileTransfer.h
    src/Group.cpp
    src/Group.h
    src/Pairing.cpp
    src/Pairing.h
    src/Trust.cpp
    src/Trust.h
    third_party/monocypher/monocypher.c
    third_party/monocypher/monocypher.h
    src/Discovery.cpp
    src/Emoji.cpp
    src/Emoji.h
    src/Markup.cpp
    src/Markup.h
    src/Snapshot.cpp
    src/Snapshot.h
    src/Discovery.h
    src/Kitten.cpp
    src/Kitten.h
    src/KittenArt.cpp
    src/KittenArt.h
    src/Ledges.cpp
    src/Ledges.h
    src/PeerLink.cpp
    src/PeerLink.h
    src/PetPacks.cpp
    src/PetPacks.h
    src/PetPicker.cpp
    src/PetPicker.h
    src/PetSync.cpp
    src/PetSync.h
    src/PetWidget.cpp
    src/PetWidget.h
    src/Play.cpp
    src/Play.h
    src/Polls.cpp
    src/Polls.h
    src/Ux.cpp
    src/Ux.h
    src/TestClock.h
    src/Yard.cpp
    src/Yard.h
    src/StickyNote.cpp
    src/StickyNote.h
    src/SpriteKitten.cpp
    src/SpriteKitten.h
    lanpet.qrc
)
target_include_directories(lanpet PRIVATE third_party/monocypher)
target_link_libraries(lanpet PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
)
if(WIN32)
    target_link_libraries(lanpet PRIVATE crypt32 dwmapi)   # DPAPI for the identity key; window bounds
endif()
target_compile_definitions(lanpet PRIVATE LANPET_VERSION="${PROJECT_VERSION}")
