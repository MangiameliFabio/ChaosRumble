# Engine Only

file(GLOB_RECURSE ChaosEngine-src "*.cpp")
file(GLOB_RECURSE ChaosEngine-hpp "*.h")

set(CHAOSENGINE_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR} CACHE PATH "" FORCE)

add_library(ChaosEngine ${ChaosEngine-src} ${ChaosEngine-hpp})
target_link_libraries(ChaosEngine ${SGE_LIBRARIES})

# Set include directories for this target
target_include_directories(ChaosEngine
    PUBLIC
        ${CHAOSENGINE_INCLUDE_DIR}
)
