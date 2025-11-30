-- set minimum xmake version
set_xmakever("2.8.2")

-- includes
includes("lib/commonlibsse-ng")

-- set project
set_project("custom-skills-framework-ng")
set_version("4.0.0")
set_license("GPL-3.0")
add_requires("xbyak")
add_requires("simpleini")
add_requires("jsoncpp")
add_requires("fmt")
-- set defaults
set_languages("c++23")
set_warnings("allextra")

-- set policies
set_policy("package.requires_lock", true)

-- add rules
add_rules("mode.debug", "mode.releasedbg")
add_rules("plugin.vsxmake.autoupdate")

-- targets
target("custom-skills-framework-ng")
    -- add dependencies to target
    add_deps("commonlibsse-ng")

    -- add commonlibsse-ng plugin
    add_rules("commonlibsse-ng.plugin", {
        name = "custom-skills-framework-ng",
        author = "V1 and V2 versions by meh321 and Parapets respectively, 1.5 offsets by Fuzzlesz, VR offsets by Iamgoofball",
        description = "A port of Custom Skills Framework to alandtse's CommonLibSSE-NG branch for universal compatibility."
    })

    -- add src files
    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_headerfiles("include/**.h")
	add_includedirs("src")
    set_pcxxheader("src/PCH/PCH.h")
	add_packages("xbyak", "simpleini", "jsoncpp", "fmt")