add_library(inspector_core STATIC src/netpbm.cpp src/defects.cpp src/heatmap.cpp include/inspector/heatmap.h include/inspector/defects.h include/inspector/image.h include/inspector/netpbm.h)
target_include_directories(inspector_core PUBLIC include)
target_link_libraries(inspector_core PRIVATE inspector_options)
