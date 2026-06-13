# CMakeLists.txt for drivers component

add_library(drivers STATIC
            #Insert driver source files 
            board_pins.c
)

target_include_directories(drivers PUBLIC include)

target_link_libraries(drivers PRIVATE 
                        pico_stdlib
                        hardware_gpio
                        )