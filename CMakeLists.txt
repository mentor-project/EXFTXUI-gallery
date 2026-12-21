cmake_minimum_required(VERSION 3.25)

project(EXFTXUI-gallery)

add_subdirectory(EXFTXUI)

add_executable(exftxui_gallery)
target_compile_features(exftxui_gallery PRIVATE cxx_std_20)
target_link_libraries(exftxui_gallery PRIVATE exftxui::exftxui)
target_sources(exftxui_gallery
  PRIVATE
    gallery.cpp
    pages/ConfirmDialogPage.cpp
    pages/ControlsPage.cpp
    pages/DropdownPage.cpp
    pages/InputPage.cpp
    pages/OptionListPage.cpp
    pages/OptionPage.cpp
    pages/SliderPage.cpp
    pages/WrappedTextPage.cpp
)
