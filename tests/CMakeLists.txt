


find_package(Qt5 COMPONENTS Test Widgets REQUIRED)


add_executable(PhotoEditorTests
    main_test.cpp
    TestMainWindow.cpp
    TestMainWindow.h
)


target_sources(PhotoEditorTests PRIVATE
    ../mainwindow.cpp
    ../mainwindow.h
    ../mainwindow.ui
)


target_include_directories(PhotoEditorTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)


target_link_libraries(PhotoEditorTests
    Qt5::Widgets
    Qt5::Test
)


set_target_properties(PhotoEditorTests PROPERTIES
    AUTOUIC ON
    AUTOMOC ON
    AUTORCC ON
)
