cmake_minimum_required(VERSION 3.25)

project(lab4b LANGUAGES C)

option(SHARED_LIBS "Создание динамических библиотек" TRUE)

if(SHARED_LIBS)
	set(BUILD_TYPE_LIBS SHARED)
else()
	set(BUILD_TYPE_LIBS STATIC)
endif()

include_directories("/usr/include/graphviz/")

add_library(stack_lib ${BUILD_TYPE_LIBS}
	include/stack.h
	include/stack.c
)

add_library(list_lib ${BUILD_TYPE_LIBS}
	include/list.h
	include/list.c
)

add_library(LLRBTree_lib ${BUILD_TYPE_LIBS}
	include/LLRBTree.h
	include/LLRBTree.c
	include/LLRBTGraph.c
	include/LLRBTTiming.c
	include/LLRBTFastFindWord.c
)

add_library(utilities_lib ${BUILD_TYPE_LIBS}
	include/utilities.h
	include/utilities.c
)

add_executable(lab4b src/main.c src/manager.c)

target_link_libraries(lab4b
	PRIVATE LLRBTree_lib
	PRIVATE utilities_lib
	PRIVATE stack_lib
	PRIVATE list_lib
	PRIVATE cgraph gvc
)
