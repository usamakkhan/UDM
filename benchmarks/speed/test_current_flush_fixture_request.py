"""Fixture-request chain checks; no process, recorder, elevation or real payload."""
from pathlib import Path
import copy,json,tempfile
from preflight_app_flush_capture import fixture_request
checks=[]
with tempfile.TemporaryDirectory(prefix='udm-fixture-request-') as d:
    root=Path(d);meta=root/'meta';q=root/'queue';work=root/'work'
    for p in (meta,q,work):p.mkdir()
    request_id='a'*32
    files={meta/'request-private.json':dict(requestId=request_id,workerPid=7),
           q/('request-'+request_id+'.json'):dict(action='trace',prefix='u1234abcd',captureRoot=str(meta),dataRoot=str(work),controllerPid=9),
           meta/'controller-private.json':dict(pid=9,work=str(work),queue=str(q)),
           meta/'ready.json':dict(started=True,expectedParent=9,collectorPid=11),
           meta/'collector-pid.json':dict(pid=11,accepted=True)}
    def install(values):
        for p,v in values.items():p.write_text(json.dumps(v),encoding='utf-8')
    install(files);assert fixture_request(meta,q,7)['prefix']=='u1234abcd';checks.append('Authoritative queued prefix works with ID-only pointer')
    v=copy.deepcopy(files);v[meta/'request-private.json']['prefix']='u1234abcd';install(v);assert fixture_request(meta,q,7)['prefix']=='u1234abcd';checks.append('Matching optional copied prefix')
    mutations=[('request-id',meta/'request-private.json','requestId','../outside'),
      ('worker',meta/'request-private.json','workerPid',8),
      ('prefix',q/('request-'+request_id+'.json'),'prefix','wrong'),
      ('copied-prefix',meta/'request-private.json','prefix','uffffffff'),
      ('operation',q/('request-'+request_id+'.json'),'action','shell'),
      ('capture',q/('request-'+request_id+'.json'),'captureRoot',str(root/'other')),
      ('data',q/('request-'+request_id+'.json'),'dataRoot',str(root/'other')),
      ('parent',q/('request-'+request_id+'.json'),'controllerPid',10),
      ('boolean-parent',q/('request-'+request_id+'.json'),'controllerPid',True),
      ('queue',meta/'controller-private.json','queue',str(root/'other')),
      ('readiness',meta/'ready.json','started',False),
      ('ready-parent',meta/'ready.json','expectedParent',10),
      ('collector',meta/'ready.json','collectorPid',12),
      ('boolean-collector',meta/'collector-pid.json','pid',True)]
    for name,p,k,value in mutations:
        v=copy.deepcopy(files);v[p][k]=value;install(v)
        try:fixture_request(meta,q,7)
        except (ValueError,FileNotFoundError):checks.append(name)
        else:raise AssertionError('Accepted '+name)
print(json.dumps(dict(passed=True,checks=len(checks),controls=checks,processesStarted=0,traceQueued=False)))
