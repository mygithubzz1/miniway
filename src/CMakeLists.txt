# KIWAY核心库
add_library(kiway_core STATIC
    kiway.cpp
    kiway_player.cpp
)

target_link_libraries(kiway_core
    ${ALL_LIBRARIES}
)