import truststore; truststore.inject_into_ssl()
import sys, os, shutil, time
from gradio_client import Client, handle_file
saida = sys.argv[1]; imgs = sys.argv[2:]
os.makedirs(saida, exist_ok=True)
c = Client("trellis-community/TRELLIS", verbose=False, token=__import__("huggingface_hub").get_token())
try: c.predict(api_name="/start_session")
except Exception as e: print("start_session:", str(e)[:150])
for img in imgs:
    nome = os.path.splitext(os.path.basename(img))[0]; t = time.time()
    try:
        pre = c.predict(image=handle_file(img), api_name="/preprocess_image")
        r = c.predict(image=handle_file(pre), multiimages=[], seed=0, ss_guidance_strength=7.5, ss_sampling_steps=12,
                      slat_guidance_strength=3.0, slat_sampling_steps=12, multiimage_algo="stochastic",
                      mesh_simplify=0.95, texture_size=1024, api_name="/generate_and_extract_glb")
        print(nome, "OK", round(time.time()-t), "s", flush=True)
        for f in r:
            if isinstance(f, dict): f = f.get("video") or f.get("value") or f.get("path")
            if isinstance(f, str) and os.path.exists(f) and f.lower().endswith(".glb"):
                dst = os.path.join(saida, nome + ".glb"); shutil.copy(f, dst)
                print("  ->", dst, os.path.getsize(dst)//1024, "KB", flush=True); break
        else: print("  retorno:", str(r)[:400])
    except Exception as e:
        print(nome, "ERRO", type(e).__name__, str(e)[:400], flush=True)
