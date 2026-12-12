# Stands in for "rexglue codegen <manifest>" in tests/codegen/codegen_test.cmake: reads out_directory_path and
# file_path from MANIFEST and writes what the real codegen writes there (sources, sources.cmake, codegen.d), always
# rewriting every file, as a generator that does not compare would. a.cpp's text comes from file_path's content.
file(STRINGS "${MANIFEST}" lines)
foreach(line IN LISTS lines)
    if(line MATCHES "^out_directory_path = \"(.*)\"$")
        set(out "${CMAKE_MATCH_1}")
    elseif(line MATCHES "^file_path = \"(.*)\"$")
        set(xex "${CMAKE_MATCH_1}")
    endif()
endforeach()
if(NOT out OR NOT xex OR NOT IS_ABSOLUTE "${out}" OR NOT IS_ABSOLUTE "${xex}")
    message(FATAL_ERROR "fake codegen: manifest paths not absolute: ${out} ${xex}")
endif()
file(READ "${xex}" disc)
file(WRITE "${out}/a.cpp" "// ${disc}\n")
file(WRITE "${out}/b.cpp" "// never changes\n")
file(WRITE "${out}/sources.cmake" "set(GENERATED_SOURCES \${CMAKE_CURRENT_LIST_DIR}/a.cpp \${CMAKE_CURRENT_LIST_DIR}/b.cpp)\n")
file(WRITE "${out}/codegen.d" "${out}/codegen.build.stamp: \\\n  ${MANIFEST} \\\n  ${xex}\n")
file(TOUCH "${MANIFEST}")  # the real codegen rewrites the manifest it is given
