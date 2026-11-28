qt_add_library(inspector_ui STATIC)
qt_add_qml_module(inspector_ui
  URI VisualInspector
  VERSION 1.0
  RESOURCE_PREFIX /qt/qml
  OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml/VisualInspector
  QML_FILES Main.qml
  SOURCES imageloader.h imageloader.cpp imagedocument.h imagedocument.cpp imagecanvas.h imagecanvas.cpp
)
target_include_directories(inspector_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(inspector_ui
  PUBLIC inspector_core Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Concurrent
  PRIVATE inspector_options)
