#!/usr/bin/env python3
"""Makes the download for Linux: NetGenius, its libraries and the start scripts in one folder.

package.py <program> <folder with the libraries> <extra files: server.cfg, README.txt...> <NetGenius-1.0-linux.tar.gz>

The libraries of <folder> that NetGenius needs go to lib/. What every Linux has (libc, libstdc++, the graphics
and sound drivers) is not included: the drivers of the player's PC need their own.
"""
import os
import shutil
import subprocess
import sys
import tarfile

program, libs, extras, out = sys.argv[1:5]
here = os.path.dirname(os.path.abspath(__file__))
name = os.path.basename(out)[:-len('.tar.gz')]
work = os.path.join(os.path.dirname(os.path.abspath(out)), name)
SYSTEM = ('libstdc++.so', 'libgcc_s.so')


def patchelf(*args):
    return subprocess.run(['patchelf', *args], check=True, capture_output=True, text=True).stdout


shutil.rmtree(work, ignore_errors=True)
shutil.copytree(extras, work)
os.makedirs(work + '/lib')
shutil.copy(program, work + '/NetGenius')
shutil.copy(here + '/../share/cg.256.png', work + '/netgenius.png')
for script in ('connect.sh', 'spectate.sh', 'host.sh', 'startserver.sh', 'add-to-menu.sh'):
    shutil.copy(here + '/' + script, work)
    os.chmod(work + '/' + script, 0o755)

todo = [work + '/NetGenius']
# SDL2 opens SDL3 by itself: it is not in the list of what it needs
wanted = {'libSDL3.so.0'}
done = set()
while todo or wanted:
    for lib in sorted(wanted):
        wanted.discard(lib)
        if lib in done or lib.startswith(SYSTEM) or not os.path.exists(os.path.join(libs, lib)):
            continue
        done.add(lib)
        target = work + '/lib/' + lib
        shutil.copy(os.path.realpath(os.path.join(libs, lib)), target)
        os.chmod(target, 0o755)
        todo.append(target)
    if todo:
        file = todo.pop()
        wanted.update(patchelf('--print-needed', file).split())
        patchelf('--set-rpath', '$ORIGIN/lib' if file.endswith('/NetGenius') else '$ORIGIN', file)
        subprocess.run(['strip', '--strip-unneeded', file], check=True)
os.chmod(work + '/NetGenius', 0o755)


def owner(info):
    info.uid = info.gid = 0
    info.uname = info.gname = 'root'
    return info


with tarfile.open(out, 'w:gz') as tar:
    tar.add(work, name, filter=owner)
print(len(done), 'libraries,', os.path.getsize(out), 'bytes')
