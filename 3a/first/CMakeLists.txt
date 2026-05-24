cmake_minimum_required(VERSION 3.25)

project(lab3 LANGUAGES C)

option(SHARED_LIBS "Создание динамических библиотек" TRUE)

if(SHARED_LIBS)
	set(BUILD_TYPE_LIBS SHARED)
else()
	set(BUILD_TYPE_LIBS STATIC)
endif()

add_library(listTable_lib ${BUILD_TYPE_LIBS}
	include/listTable.h
	include/listTable.c
)

add_library(utilities_lib ${BUILD_TYPE_LIBS}
	include/utilities.h
	include/utilities.c
)

add_executable(lab3 src/main.c)

target_link_libraries(lab3
	PRIVATE listTable_lib
	PRIVATE utilities_lib
)