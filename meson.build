project('BufferedLogger', 'cpp',
        version : '1.0.0',
        default_options : ['warning_level=3', 'cpp_std=c++20'])

dep = ['main.cpp',
        'src/BufferedLogger.cpp']

BufferedLogger = executable('BufferedLogger', dep, install : true)

test('test', BufferedLogger)