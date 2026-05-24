cmake_minimum_required(VERSION 3.25)

project(lab4a LANGUAGES C)

option(SHARED_LIBS "Создание динамических библиотек" TRUE)

if(SHARED_LIBS)
	set(BUILD_TYPE_LIBS SHARED)
else()
	set(BUILD_TYPE_LIBS STATIC)
endif()

include_directories("/usr/include/graphviz/")

add_library(binTree_lib ${BUILD_TYPE_LIBS}
	include/binTree.h
	include/binTree.c
	include/binTreeGraph.c
	include/binTreeTiming.c
)

add_library(utilities_lib ${BUILD_TYPE_LIBS}
	include/utilities.h
	include/utilities.c
)

add_executable(lab4a src/main.c src/manager.c)

target_link_libraries(lab4a
	PRIVATE binTree_lib
	PRIVATE utilities_lib
	PRIVATE cgraph gvc
)
