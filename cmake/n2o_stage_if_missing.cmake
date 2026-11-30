# n2o_stage_if_missing.cmake v1.00 -- copy SRC into DST_DIR only when DST_DIR has no file of that name.
# Used for game.toml: the build copy is the player's config (the launcher writes the disc path and
# settings into it), so a rebuild must not overwrite it with the repo's template.
# usage: cmake -DSRC=<file> -DDST_DIR=<dir> -P n2o_stage_if_missing.cmake
get_filename_component(_name "${SRC}" NAME)
if(NOT EXISTS "${DST_DIR}/${_name}")
    file(COPY "${SRC}" DESTINATION "${DST_DIR}")
endif()
