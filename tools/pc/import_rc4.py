#!/usr/bin/env python3
"""Import the verified RC4 source snapshot into the clean public RC3 worktree. No commit/push."""
import hashlib,pathlib,shutil,subprocess,sys
root=pathlib.Path(__file__).resolve().parents[2]
if len(sys.argv)!=2: raise SystemExit('Usage: python3 tools/pc/import_rc4.py /path/to/NanoVNA-DipStick')
repo=pathlib.Path(sys.argv[1]).resolve()
manifest='verification/publication-files.sha256'
def git(*args): return subprocess.check_output(['git','-C',str(repo),*args],text=True).strip()
subprocess.run(['sha256sum','--quiet','-c',manifest],cwd=root,check=True)
record=(root/'verification/rc04/final-image.md').read_text()
binpath=root/'NANOVNA_F/build/flash-rc4/update.bin'
if '**Pending:**' in record or not binpath.is_file() or hashlib.sha256(binpath.read_bytes()).hexdigest() not in record: raise SystemExit('First record the exact hardware-tested RC4 image.')
if git('rev-parse','--show-toplevel')!=str(repo) or git('branch','--show-current')!='rf-toolbox': raise SystemExit('Expected repository root, branch rf-toolbox.')
if git('status','--porcelain'): raise SystemExit('Repository not clean; review local changes first.')
if git('rev-parse','HEAD')!='d00f7227c1090f780124465f36e88781a9352b88': raise SystemExit('Expected public RC3 commit; inspect divergence before importing.')
paths={line[66:] for line in (root/manifest).read_text().splitlines() if line}|{manifest}
tracked=set(git('ls-files').splitlines())
# Explicit cleanup of obsolete root-level release instructions; old tags retain them.
allowed_removals={'RELEASE-v0.4.0-RC3.md', 'README-TDR-ANALYZER-exp3.md', 'RC3-PUBLICATION.md', 'README-TDR-ANALYZER-exp2.md', 'VALIDACION-V0.4.0-RC1.md', 'RELEASE-v0.4.0-RC2.md', 'LEEME-V0.4.0-RC3.md', 'LEEME-V0.4.0-RC2.md', 'tools/pc/import_rc3.py', 'tools/pc/record_rc3_validation.py'}
removed=tracked-paths
if removed-allowed_removals: raise SystemExit('Unexpected tracked files absent in RC4 snapshot; review: '+str(removed-allowed_removals))
for name in sorted(removed):
    dest=repo/name
    if dest.is_symlink() or any(p.is_symlink() for p in dest.parents if p!=repo): raise SystemExit('Symlink target not supported: '+name)
for name in sorted(paths):
    source=root/name; dest=repo/name
    if dest.is_symlink() or any(p.is_symlink() for p in dest.parents if p!=repo): raise SystemExit('Symlink target not supported: '+name)
    dest.parent.mkdir(parents=True,exist_ok=True); shutil.copy2(source,dest)
subprocess.run(['sha256sum','--quiet','-c',manifest],cwd=repo,check=True)
if removed:
    subprocess.run(['git','-C',str(repo),'rm','--',*sorted(removed)],check=True)
subprocess.run(['git','-C',str(repo),'add','-A'],check=True)
if set(git('ls-files').splitlines())!=paths: raise SystemExit('Staged tracked files differ from manifest; review.')
print('RC4 imported and staged. Review git diff --cached --stat. No commit, push or release performed.')
