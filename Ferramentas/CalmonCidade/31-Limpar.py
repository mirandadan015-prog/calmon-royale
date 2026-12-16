# Console do Unreal Editor: py "E:/CalmonCidade/31-Limpar.py"
import runpy
from pathlib import Path
_pasta_cc = Path(globals().get('__file__') or 'E:/CalmonCidade/31-Limpar.py').resolve().parent
if not (_pasta_cc/'cidade/__init__.py').is_file():
    _pasta_cc = Path('E:/CalmonCidade')
runpy.run_path(str(_pasta_cc/'iniciar.py'))['rodar'](_pasta_cc, 31)
