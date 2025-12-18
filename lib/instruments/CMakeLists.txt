add_library(instruments instrument_factory.cpp sampler.cpp sine.cpp square.cpp triangle.cpp)

target_link_libraries(instruments wavtools effects)
