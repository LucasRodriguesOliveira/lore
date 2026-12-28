function(lore_add_sample name)
  add_executable(${name} ${ARGN})
  target_link_libraries(${name} PRIVATE lore::lore lore_compile_options)
endfunction()

lore_add_sample(Hello hello/main.cpp)
lore_add_sample(Fill fill/main.cpp)
lore_add_sample(Input input/main.cpp)
