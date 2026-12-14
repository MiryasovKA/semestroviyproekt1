cmake_minimum_required(VERSION 3.20)
project(ComputerTriviaQuiz C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Lua REQUIRED)

# ---------- Ядро ----------
add_library(core STATIC
    core/game.c
    core/api.c
    core/screen.c
)
target_include_directories(core PUBLIC core ${LUA_INCLUDE_DIR})
target_link_libraries(core PUBLIC ${LUA_LIBRARIES})

# ---------- Платформы ----------
if(NOT EMSCRIPTEN)
    add_executable(trivia_terminal 
        platform/terminal/main.c 
        logic/quiz.lua 
        data/questions.txt
    )
  
    if(WIN32)
        target_link_libraries(trivia_terminal PRIVATE core)
    else()
        target_link_libraries(trivia_terminal PRIVATE core m)
    endif()

    add_custom_command(TARGET trivia_terminal POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/logic $<TARGET_FILE_DIR:trivia_terminal>/logic
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:trivia_terminal>/data
    )
else()
    add_executable(trivia_web 
        platform/web/web_main.c 
        logic/quiz.lua 
        data/questions.txt
    )
    target_link_libraries(trivia_web PRIVATE core)
    set_target_properties(trivia_web PROPERTIES
        SUFFIX ".js"
        LINK_FLAGS "--preload-file ${CMAKE_SOURCE_DIR}/data/questions.txt@/data/questions.txt \
                    --preload-file ${CMAKE_SOURCE_DIR}/logic/quiz.lua@/logic/quiz.lua \
                    -s ASYNCIFY=1 \
                    -s ALLOW_MEMORY_GROWTH=1 \
                    -s EXIT_RUNTIME=0"
    )
endif()