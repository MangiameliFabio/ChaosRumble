# Game Only

file(GLOB_RECURSE ChaosRumble-src "*.h" "*.cpp")

add_executable(ChaosRumble ${ChaosRumble-src})

target_include_directories(ChaosRumble PUBLIC ${CHAOSENGINE_INCLUDE_DIR})

target_link_libraries(ChaosRumble ChaosEngine ${SGE_LIBRARIES})

# Copy project data to output path
file(COPY data DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/Debug)
file(COPY data DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/Release)
file(COPY data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

IF (WIN32)
	## Copy dll's to output path
	file(COPY ${SGE_LIBRARIES_SHARED} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/Debug)
	file(COPY ${SGE_LIBRARIES_SHARED} DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/Release)
	file(COPY ${SGE_LIBRARIES_SHARED} DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
ENDIF(WIN32)

function(watch directory)
    set_property(
        DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        APPEND
        PROPERTY CMAKE_CONFIGURE_DEPENDS ${directory}
    )
endfunction()

set(SCENE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/Data/Scenes)
# Watch the Scenes directory for changes
watch(${SCENE_DIRECTORY})
set(SPRITE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/Data/Sprites)
# Watch the Sprites directory for changes
watch(${SPRITE_DIRECTORY})
set(AUDIO_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/Data/Audio)
# Watch the Audio directory for changes
watch(${AUDIO_DIRECTORY})