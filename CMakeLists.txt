cmake_minimum_required(VERSION 3.14)
project(nmea_generator)

find_package(autoware_cmake REQUIRED)

autoware_package()

ament_auto_add_library(nmea_generator_node SHARED
  src/nmea_generator.cpp
)

add_library(nmealib SHARED
  extern/nmealib/src/context.c   
  extern/nmealib/src/generator.c  
  extern/nmealib/src/info.c   
  extern/nmealib/src/parser.c    
  extern/nmealib/src/time.c
  extern/nmealib/src/generate.c  
  extern/nmealib/src/gmath.c      
  extern/nmealib/src/parse.c  
  extern/nmealib/src/sentence.c  
  extern/nmealib/src/tok.c
)

target_include_directories(nmealib
  PUBLIC extern/nmealib/include
)

# Ignore warnings from legacy nmealib
target_compile_options(nmealib PRIVATE
  -Wno-error
  -Wno-implicit-fallthrough
  -Wno-unused-parameter
  -Wno-unused-but-set-variable
  -Wno-pedantic
)

target_link_libraries(nmea_generator_node nmealib)

rclcpp_components_register_node(nmea_generator_node
  PLUGIN "nmea_generator::NmeaGenerator"
  EXECUTABLE nmea_generator
)

ament_auto_package(INSTALL_TO_SHARE
  launch
)
