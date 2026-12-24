import os, subprocess, tempfile, sys, shutil
root=tempfile.mkdtemp(prefix='brassyn-gnu-')
gnu=r'D:\GNU'
def put(name,data):
    with open(os.path.join(root,name),'wb') as f: f.write(data)
def get(name):
    with open(os.path.join(root,name),'rb') as f: return f.read()
def call(name,args=(),data=None,code=0):
    p=subprocess.Popen([os.path.join(gnu,name+'.exe')]+list(args),cwd=root,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    out,err=p.communicate(data)
    if p.returncode!=code: raise AssertionError('exit %s expected %s; stderr=%r stdout=%r'%(p.returncode,code,err,out))
    return out
def norm(s): return s.replace('\r\n','\n')
def exact(name,args,expected,data=None):
    actual=norm(call(name,args,data))
    if actual!=expected: raise AssertionError('%r != %r'%(actual,expected))
def cat(): exact('cat',['sample.txt'],sample)
def cut(): exact('cut',['-d',':','-f','2'],'beta\ndelta\n','alpha:beta\ngamma:delta\n')
def diff():
    exact('diff',['sample.txt','same.txt'],'')
    call('diff',['sample.txt','different.txt'],code=1)
def find():
    out=norm(call('find',['search','-name','findme.txt'])).replace('\\','/').strip()
    assert out=='search/findme.txt',repr(out)
def grep():
    exact('grep',['Phoenix','sample.txt'],'Phoenix\n')
    call('grep',['not-present','sample.txt'],code=1)
def head(): exact('head',['-n','2','sample.txt'],'Zulu\nPhoenix\n')
def ls(): exact('ls',['-1','search'],'findme.txt\n')
def mkdir():
    call('mkdir',['newdir']); assert os.path.isdir(os.path.join(root,'newdir'))
def mv():
    put('old.txt','rename\n'); call('mv',['old.txt','new.txt'])
    assert not os.path.exists(os.path.join(root,'old.txt')) and get('new.txt')=='rename\n'
def rm():
    put('remove.txt','only disposable fixture\n'); call('rm',['remove.txt'])
    assert not os.path.exists(os.path.join(root,'remove.txt'))
def sed(): exact('sed',['s/Phoenix/PHX/','sample.txt'],'Zulu\nPHX\nAlpha\nAlpha\n')
def sort(): exact('sort',['sample.txt'],'Alpha\nAlpha\nPhoenix\nZulu\n')
def tail(): exact('tail',['-n','1','sample.txt'],'Alpha\n')
def tee():
    exact('tee',['tee.txt'],'tee data\n','tee data\n'); assert norm(get('tee.txt'))=='tee data\n'
def tr(): exact('tr',['a-z','A-Z'],'ABC\n','abc\n')
def uniq(): exact('uniq',['sample.txt'],'Zulu\nPhoenix\nAlpha\n')
def wc(): assert norm(call('wc',['-l','sample.txt'])).split()[0]=='4'
def xargs(): exact('xargs',['-n','1',os.path.join(gnu,'cat.exe')],sample,'sample.txt\n')
def gzip():
    packed=call('gzip',['-c','sample.txt']); assert packed[:2]=='\x1f\x8b'
    put('packed.gz',packed); assert norm(call('gzip',['-dc','packed.gz']))==sample
def tar():
    call('tar',['-cf','pack.tar','sample.txt'])
    assert norm(call('tar',['-tf','pack.tar'])).strip()=='sample.txt'
    os.mkdir(os.path.join(root,'out'))
    call('tar',['-xf','pack.tar','-C','out'])
    assert norm(get(os.path.join('out','sample.txt')))==sample
sample='Zulu\nPhoenix\nAlpha\nAlpha\n'
put('sample.txt',sample); put('same.txt',sample); put('different.txt','changed\n')
os.mkdir(os.path.join(root,'search')); put(os.path.join('search','findme.txt'),'fixture\n')
tests=[cat,cut,diff,find,grep,head,ls,mkdir,mv,rm,sed,sort,tail,tee,tr,uniq,wc,xargs,gzip,tar]
failed=0
for check in tests:
    try:
        check()
        print('GNU %s PASS'%check.__name__)
    except Exception as exc:
        failed+=1
        print('GNU %s FAIL %s'%(check.__name__,exc))
    sys.stdout.flush()
print('GNU_RESULT %d/%d PASS'%(len(tests)-failed,len(tests)))
if not failed: shutil.rmtree(root)
else: print('Preserved fixtures: %s'%root)
sys.exit(1 if failed else 0)
