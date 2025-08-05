import os
import sys

if (len(sys.argv) < 2):
    print(f"{sys.argv[0]}: missing arguments <html_file> <header_file>")
    exit(1)

html_file = sys.argv[1]
header_file = sys.argv[2]
variable_name = html_file.replace('.', '_')

with open(html_file, 'r') as f:
    html_content = f.read()

with open(header_file, 'w') as f:
    f.write(f'#ifndef {variable_name.upper()}_H\n')
    f.write(f'#define {variable_name.upper()}_H\n\n')
    f.write(f'const char {variable_name}[] PROGMEM = R"rawliteral(\n')
    f.write(html_content)
    f.write(f')rawliteral";\n\n')
    f.write('#endif\n')

