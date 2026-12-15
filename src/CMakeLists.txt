add_library(lore INTERFACE)
add_library(lore::lore ALIAS lore)

target_include_directories(lore INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(lore INTERFACE cxx_std_20)
target_link_libraries(lore INTERFACE owl::owl)
