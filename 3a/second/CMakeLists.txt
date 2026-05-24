cmake_minimum_required(VERSION 3.25)

project(lab3 LANGUAGES C)

option(SHARED_LIBS "Создание динамических библиотек" TRUE)
option(USE_ITERATOR "Использование итератора" TRUE)

if(SHARED_LIBS)
	set(BUILD_TYPE_LIBS SHARED)
else()
	set(BUILD_TYPE_LIBS STATIC)
endif()

if(USE_ITERATOR)
	set(BUILD_FILE_LIBS include/listTable.c include/listTableIterator.c)
	set(BUILD_FILE_SRC src/managerIterator.c)
else()
	set(BUILD_FILE_LIBS include/listTable.c)
	set(BUILD_FILE_SRC src/manager.c)
endif()

add_library(listTable_lib ${BUILD_TYPE_LIBS}
	include/listTable.h
	${BUILD_FILE_LIBS}
)

add_library(utilities_lib ${BUILD_TYPE_LIBS}
	include/utilities.h
	include/utilities.c
)

add_executable(lab3 src/main.c ${BUILD_FILE_SRC})

target_link_libraries(lab3
	PRIVATE listTable_lib
	PRIVATE utilities_lib
)