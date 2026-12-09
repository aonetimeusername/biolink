cmake_minimum_required(VERSION 3.15)
project(BioLink C)
include(GenerateG3A)
find_package(Gint 2.9 REQUIRED)
add_executable(biolink main.c font.c tasks.c phrases.c answers.c)
target_compile_options(biolink PRIVATE -Wall -Wextra -Os)
target_link_libraries(biolink Gint::Gint)
generate_g3a(TARGET biolink OUTPUT "BIOLINK.g3a" NAME "BioLink"
  ICONS icon-uns.png icon-sel.png)
