project('swe_agent_2026', 'c', version : '1.1.0', default_options : ['c_std=c11', 'warning_level=2'])

c = meson.get_compiler('c')
deps = [dependency('threads'), dependency('dl')]

executable('swe_agent_2026', 'bin/main.c', 'src/playlist.c', 'src/events.c', dependencies : deps, install : true)
