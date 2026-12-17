#!/usr/bin/env python3
"""Import the verified RC3 source snapshot into the clean public RC2 worktree. No commit/push."""
import hashlib,pathlib,shutil,subprocess,sys
root=pathlib.Path(__file__).resolve().parents[2]
if len(sys.argv)!=2: raise SystemExit('Usage: python3 tools/pc/import_rc3.py /path/to/NanoVNA-DipStick')
repo=pathlib.Path(sys.argv[1]).resolve()
manifest='verification/publication-files.sha256'
def git(*args): return subprocess.check_output(['git','-C',str(repo),*args],text=True).strip()
subprocess.run(['sha256sum','--quiet','-c',manifest],cwd=root,check=True)
record=(root/'verification/rc03/final-image.md').read_text()
binpath=root/'NANOVNA_F/build/flash-rc3/update.bin'
if '**Pending:**' in record or not binpath.is_file() or hashlib.sha256(binpath.read_bytes()).hexdigest() not in record: raise SystemExit('First record the exact hardware-tested RC3 image.')
if git('rev-parse','--show-toplevel')!=str(repo) or git('branch','--show-current')!='rf-toolbox': raise SystemExit('Expected repository root, branch rf-toolbox.')
if git('status','--porcelain'): raise SystemExit('Repository not clean; review local changes first.')
if git('rev-parse','HEAD')!='392f6a3783fcf75d8f10b88e1dd0627d9ff4bfe3': raise SystemExit('Expected public RC2 commit; inspect divergence before importing.')
paths={line[66:] for line in (root/manifest).read_text().splitlines() if line}|{manifest}
tracked=set(git('ls-files').splitlines())
if tracked-paths: raise SystemExit('RC2 has tracked files absent in RC3 snapshot; review: '+str(tracked-paths))
for name in sorted(paths):
    source=root/name; dest=repo/name
    if dest.is_symlink() or any(p.is_symlink() for p in dest.parents if p!=repo): raise SystemExit('Symlink target not supported: '+name)
    dest.parent.mkdir(parents=True,exist_ok=True); shutil.copy2(source,dest)
subprocess.run(['sha256sum','--quiet','-c',manifest],cwd=repo,check=True)
subprocess.run(['git','-C',str(repo),'add','-A'],check=True)
if set(git('ls-files').splitlines())!=paths: raise SystemExit('Staged tracked files differ from manifest; review.')
print('RC3 imported and staged. Review git diff --cached --stat. No commit, push or release performed.')
