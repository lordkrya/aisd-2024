cmake_minimum_required(VERSION 3.25)

project(lab3 LANGUAGES C)

option(SHARED_LIBS "Создание динамических библиотек" TRUE)
option(LIST_QUEUE "Использование очереди на основе списка" TRUE)

if(SHARED_LIBS)
	set(BUILD_TYPE_LIBS SHARED)
else()
	set(BUILD_TYPE_LIBS STATIC)
endif()

if(LIST_QUEUE)
	set(BUILD_TYPE_QUEUE listQueue.c)
	add_compile_definitions(LIST_QUEUE)
else()
	set(BUILD_TYPE_QUEUE vectorQueue.c)
endif()

add_library(queue_lib ${BUILD_TYPE_LIBS}
	include/queue.h
	include/${BUILD_TYPE_QUEUE}
)

add_library(table_lib ${BUILD_TYPE_LIBS}
	include/vectorTable.h
	include/vectorTable.c
)

add_executable(lab3 src/main.c src/processSimulation.c)

target_link_libraries(lab3
	PRIVATE queue_lib
	PRIVATE table_lib
	PRIVATE m
)

