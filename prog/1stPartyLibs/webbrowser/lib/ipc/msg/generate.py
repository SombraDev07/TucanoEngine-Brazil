import os
import sys

_tucano2 = os.environ.get('TUCANO2_DIR', os.path.join('D:\\', 'tucano2'))
_flatc = os.path.join(_tucano2, 'tools', 'util', 'flatc')
if sys.platform.startswith('win'):
  _flatc += '.exe'

_args = ['--cpp', '--scoped-enums']

def is_schema(f):
  return os.path.isfile(f) and f.endswith('.fbs')

schemas = [f for f in os.listdir(os.curdir) if is_schema(f)]

cmd = ' '.join([_flatc] + _args + schemas)
print(cmd)
os.system(cmd)
