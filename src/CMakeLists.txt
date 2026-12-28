# The lore library: a static archive (liblore.a)

add_library(lore STATIC
  Engine.cpp
  RGBA.cpp
  Canvas.cpp
  Input.cpp
  # Debug.cpp
  # Sprite.cpp
  # Text.cpp
  # Audio.cpp
)

add_library(lore::lore ALIAS lore)

target_include_directories(lore
  PUBLIC
    ${PROJECT_SOURCE_DIR}/include
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(lore
  SYSTEM PRIVATE
    ${PROJECT_SOURCE_DIR}/vendors/stb
    ${PROJECT_SOURCE_DIR}/vendors/miniaudio
)

target_compile_features(lore PUBLIC cxx_std_20)
target_link_libraries(lore PRIVATE lore_compile_options)
target_link_libraries(lore PRIVATE owl::owl)

if(LORE_WITH_TEXT)
  target_link_libraries(lore PRIVATE Freetype::Freetype)
  target_compile_definitions(lore PRIVATE LORE_WITH_TEXT=1)
endif()

if(LORE_WITH_AUDIO)
  target_link_libraries(lore PRIVATE Threads::Threads ${CMAKE_DL_LIBS} m)
  target_compile_definitions(lore PRIVATE LORE_WITH_AUDIO=1)
endif()
