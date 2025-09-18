#SETTINGS
############################
# 主UDF源文件（必须有，且只能一个，包含DEFINE_XXX宏，只能生成一个动态库，若需要生成多个则需要分多次生成）
set(UDF_MAIN_SRC example.cpp)

# 辅助源文件（可多个，可为空）
set(UDF_AUX_SRC 
    utils.cpp
    xxx.cpp      //可直接写文件名，表示当前路径
    xxxx/xxxx.cpp  //可添加相对路径源文件
)

set(DIM 2d)             # 3D
set(PREC dp)            # Precision: dp=double precision, empty for single precision
set(PARALLEL TRUE)      # Parallel or Serial
SET(RELEASE 22.1.0)     # 22.2.0=Fluent 2022R2
SET(FLUENT_ARCH win64)  # Windows 64bit
set(LIB_RELEASE 2210)   # 2220=Fluent 2022R2

# 过滤存在的辅助源文件
set(UDF_AUX_SRC_FILTERED)
foreach(SRC_FILE ${UDF_AUX_SRC})
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_FILE}")
        list(APPEND UDF_AUX_SRC_FILTERED ${SRC_FILE})
    endif()
endforeach()

set(CSOURCES ${UDF_MAIN_SRC} ${UDF_AUX_SRC_FILTERED})
#############################

cmake_minimum_required(VERSION 3.19)
project(udf LANGUAGES C CXX)

# Get FLUENT_INC from environment variable
string(SUBSTRING ${LIB_RELEASE} 0 3 SHORTVER)
string(APPEND ROOT_PATH AWP_ROOT ${SHORTVER})
string(APPEND FLUENT_INC $ENV{${ROOT_PATH}} "\\fluent")

# Remove outdated c and h files
file(REMOVE "${PROJECT_SOURCE_DIR}/support/*.c" "${PROJECT_SOURCE_DIR}/support/*.h")

# Generate udf_names.c based on MAIN UDF file only (not auxiliary files)
file(STRINGS ${UDF_MAIN_SRC} FUNCS REGEX "^ *DEFINE_[_A-Z]+ *\\(.*\\)")
set(FUNCS_DECL "")
set(FUNCS_DATA "")
foreach(F IN LISTS FUNCS)
    string(REGEX REPLACE "^ *(DEFINE_[_A-Z]+ *\\(.*\\)).*"
            "extern \\1;\n" FN ${F})
    string(REGEX REPLACE "^ *DEFINE_([_A-Z]+) *\\( *([_a-zA-Z0-9]+).*\\).*"
            "{\"\\2\", (void (*)(void))\\2, UDF_TYPE_\\1},\n" UDFDATA ${F})
    set(FUNCS_DECL ${FUNCS_DECL}${FN})
    set(FUNCS_DATA ${FUNCS_DATA}${UDFDATA})
endforeach()
configure_file(${PROJECT_SOURCE_DIR}/support/udf_names.c.in ${PROJECT_SOURCE_DIR}/support/udf_names.c)

# Generate udf io header with fluent's resolve command (only for main UDF file)
if(WIN32)
    execute_process(COMMAND "${FLUENT_INC}\\ntbin\\win64\\resolve.exe" -udf "${PROJECT_SOURCE_DIR}\\${UDF_MAIN_SRC}" -head_file ud_io1.h
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}/support
    )
endif()

# Add actual project files of parallel (host/node) or serial.
if (PARALLEL)
    add_subdirectory(support/host)
    add_subdirectory(support/node)
else ()
    add_subdirectory(support/serial)
endif ()