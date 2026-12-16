"""O console do editor executa os scripts numerados com o comando py."""
import importlib.util
from pathlib import Path
import sys


def rodar(pasta, etapa):
    import unreal
    pasta = Path(pasta).resolve()
    nome = '_calmon_cidade_local'
    # Espaço de nomes exclusivo. Ao reinstalar, o editor lê os scripts atuais.
    for chave in tuple(sys.modules):
        if chave==nome or chave.startswith(nome+'.'):
            del sys.modules[chave]
    especificacao = importlib.util.spec_from_file_location(nome,pasta/'cidade/__init__.py',
                                                          submodule_search_locations=[str(pasta/'cidade')])
    modulo = importlib.util.module_from_spec(especificacao)
    sys.modules[nome] = modulo
    try:
        especificacao.loader.exec_module(modulo)
        editor = importlib.import_module(nome+'.editor')
        return editor.executar(unreal,etapa,pasta)
    except Exception as exc:
        unreal.log_error(f'Calmon • etapa {etapa} interrompida • {exc}')
        raise
