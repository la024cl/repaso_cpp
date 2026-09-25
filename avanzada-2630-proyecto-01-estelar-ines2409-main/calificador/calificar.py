#!/usr/bin/env python3
"""Corre los casos de casos.json contra su programa y saca la nota sobre 5.0.

Esto es lo mismo que corre en GitHub en cada push. Los casos estan en
casos.json, al lado: leanlos, son los que se van a correr.
"""

import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import unicodedata
from pathlib import Path

AQUI = Path(__file__).resolve().parent
# RAIZ  = el repositorio que se califica (de donde sale src/).
# FIJOS = de donde salen casos/ y datos/. En el repo del estudiante son el
#         mismo sitio; cuando esto corre desde el autograder del docente,
#         FIJOS apunta al paquete del profesor: nadie se califica contra unos
#         casos de prueba que edito la propia pareja.
RAIZ = Path(os.environ.get("PROYECTO_RAIZ") or AQUI.parent).resolve()
FIJOS = Path(os.environ.get("PROYECTO_FIJOS") or RAIZ).resolve()
CASOS = json.loads((AQUI / "casos.json").read_text(encoding="utf-8"))
TIEMPO = 30

LARGO_NOMBRE = CASOS["formato"]["largoNombre"]
LARGO_FECHA = CASOS["formato"]["largoFecha"]
TAM_MARCA = CASOS["formato"]["tamMarca"]
MAGIA = CASOS["formato"]["magia"].encode("ascii")
VERSION = CASOS["formato"]["version"]
TABLA = "leaderboard.bin"


# ── comparacion tolerante ──────────────────────────────────────────────────
def norm(s):
    s = unicodedata.normalize("NFKD", s)
    s = "".join(c for c in s if not unicodedata.combining(c))
    s = s.lower()
    s = re.sub(r"[^a-z0-9=|/_.: -]", " ", s)
    return re.sub(r"[ \t]+", " ", s).strip()


def tiene_palabras(obtenido, palabras):
    """Palabras completas: 'correcta' no puede darse por buena dentro de
    'firma incorrecta'. Las tildes, las mayusculas y los espacios de mas
    siguen sin importar, que de eso se encarga norm()."""
    o = norm(obtenido)
    return all(re.search(rf"\b{re.escape(norm(x))}\b", o) for x in palabras)


# clave=valor, aguantando que el prompt haya quedado pegado adelante
# ("accion> estado=..." cuando la entrada viene de un archivo y no hay eco).
LINEA = re.compile(r"^(?:[^=\n]{0,24}>[ \t]*)?([A-Za-z_][A-Za-z0-9_]*)=(.*)$")


def pares(salida):
    """Todas las lineas clave=valor, en orden y sin perder las repetidas."""
    out = []
    for linea in salida.splitlines():
        m = LINEA.match(linea.rstrip())
        if m:
            out.append((m.group(1).lower(), m.group(2).strip()))
    return out


def valores(salida, clave):
    return [v for k, v in pares(salida) if k == clave]


def campos(valor):
    """'jugando|2|1|1/9|196' -> ['jugando', '2', '1', '1/9', '196']"""
    return [t.strip() for t in valor.split("|")]


# ── correr el programa del estudiante ──────────────────────────────────────
class Programa:
    """Cada guion se reintenta una vez: en una maquina cargada, el primer
    arranque de un binario recien compilado puede tardar. Si aun asi falla,
    queda escrito en el detalle, para que un cero nunca sea silencioso."""

    def __init__(self, binario, cwd, inf=None):
        self.binario, self.cwd, self.inf = binario, cwd, inf

    def preparar(self, previa):
        destino = self.cwd / TABLA
        destino.unlink(missing_ok=True)
        if previa:
            origen = FIJOS / "casos" / previa
            if origen.exists():
                shutil.copy(origen, destino)
            elif self.inf:
                self.inf.linea(f"  falta casos/{previa}")

    def __call__(self, guion, previa=None, binario=None, entorno=None):
        ruta = FIJOS / "casos" / f"{guion}.guion"
        if not ruta.exists():
            if self.inf:
                self.inf.linea(f"  falta casos/{guion}.guion")
            return "", ""
        self.preparar(previa)
        amb = dict(os.environ)
        amb.update(entorno or {})
        fallo = ""
        for _ in (1, 2):
            try:
                with open(ruta, "rb") as entrada:
                    r = subprocess.run([str(binario or self.binario)], cwd=self.cwd,
                                       stdin=entrada, capture_output=True,
                                       text=True, errors="replace",
                                       timeout=TIEMPO, env=amb)
                return r.stdout, r.stderr
            except subprocess.TimeoutExpired:
                fallo = (f"'{guion}' no termino en {TIEMPO}s. Ojo: el programa "
                         "tiene que salir solo cuando se le acaba la entrada.")
            except OSError as e:
                fallo = f"'{guion}' no se pudo ejecutar ({e.strerror})"
        if self.inf:
            self.inf.linea(f"  NO CORRIO: {fallo}")
        return "", ""


# ── informe ────────────────────────────────────────────────────────────────
class Informe:
    TITULO = "Proyecto 01 — Colonización Estelar"

    def __init__(self):
        self.criterios, self.detalle, self.descalificado = [], [], None
        self.aviso = []          # va debajo de la nota, no suma ni resta

    def criterio(self, clave, obtenido):
        c = CASOS["criterios"][clave]
        pts = max(0.0, min(float(obtenido), c["tope"]))
        self.criterios.append((c["emoji"], c["nombre"], round(pts, 2), c["tope"]))

    def linea(self, t):
        self.detalle.append(t)

    def nota(self):
        return 0.0 if self.descalificado else round(sum(c[2] for c in self.criterios), 1)

    # Las lineas de detalle que arrancan con espacios son problemas concretos;
    # las que no, son el resumen de cada criterio.
    TOPE_FALLAS = 15

    def _fallas(self):
        todas = [d.strip() for d in self.detalle if d[:1] == " " and d.strip()]
        if len(todas) <= self.TOPE_FALLAS:
            return todas
        resto = len(todas) - self.TOPE_FALLAS
        return todas[:self.TOPE_FALLAS] + [
            f"... y {resto} mas, en el detalle completo"]

    def _marca(self, pts, tope):
        # Los tres de un solo codepoint, para que la columna quede pareja.
        if pts >= tope:
            return "✅"
        return "🟡" if pts > 0 else "❌"

    @staticmethod
    def _barra(pts, tope, ancho=10):
        llenos = int(round(ancho * (pts / tope))) if tope else 0
        return "█" * llenos + "░" * (ancho - llenos)

    def markdown(self):
        nota = self.nota()
        # GitHub pinta estos bloques: verde, amarillo y rojo. El corte es 3.0.
        tipo = "TIP" if nota >= 4 else ("WARNING" if nota >= 3 else "CAUTION")
        s = [f"## {self.TITULO}", "",
             f"> [!{tipo}]",
             f"> ## Nota tentativa: {nota:.1f} / 5.0"]
        if self.descalificado:
            s += ["> ", f"> {self.descalificado}"]
        s += ["", "| | Criterio | Avance | Puntos |", "|:--:|---|---|--:|"]
        s += [f"| {self._marca(p, t)} | {e} {n} | `{self._barra(p, t)}` | {p:.2f} / {t:.1f} |"
              for e, n, p, t in self.criterios]
        fallas = self._fallas()
        if fallas:
            s += ["", "### Qué arreglar", "", "```diff"]
            s += [f"- {f}" for f in fallas]
            s += ["```"]
        if self.aviso:
            s += [""] + self.aviso
        s += ["", "> [!NOTE]",
              "> **Tentativa quiere decir tentativa.** Esta cifra sale de lo que una",
              "> maquina puede medir sola, y esta aca para que sepan como van. La nota",
              "> definitiva la ponen el profesor y la monitora, que ademas miran el",
              "> codigo, los commits, los documentos y la defensa oral.",
              "", "<details><summary>Detalle completo</summary>", ""]
        s += ["    " + d for d in self.detalle]
        s += ["", "</details>"]
        return "\n".join(s)

    def terminal(self):
        # Color en la terminal y en el log de Actions; nunca en los archivos.
        vivo = (sys.stdout.isatty() or os.environ.get("GITHUB_ACTIONS")) \
            and not os.environ.get("NO_COLOR")

        def c(codigo, txt):
            return f"\033[{codigo}m{txt}\033[0m" if vivo else txt

        def tono(pts, tope):
            return "32" if pts >= tope else ("33" if pts > 0 else "31")

        nota = self.nota()
        s = ["", c("1", "  " + self.TITULO), ""]
        for e, n, p, t in self.criterios:
            s.append(f"  {self._marca(p, t)} {e} {n:<24} "
                     f"{c(tono(p, t), self._barra(p, t))}  {p:.2f} / {t:.1f}")
        s += ["", f"  {c('1;' + tono(nota, 5.0), f'Nota tentativa  {nota:.1f} / 5.0')}"]
        if self.descalificado:
            s += ["", "  " + c("1;31", self.descalificado)]
        fallas = self._fallas()
        if fallas:
            s += ["", c("1", "  Que arreglar")]
            s += [f"    {c('31', '·')} {f}" for f in fallas]
        avisos = [a for a in self.aviso if not re.match(r"^>\s*\[!", a)]
        if avisos:
            s.append("")
            s += ["  " + re.sub(r"[*`]|^>\s?", "", a).strip() for a in avisos]
        return "\n".join(s + [""])

    def imprimir(self):
        self.texto = self.markdown()
        print(self.terminal())
        # Bajo el runner de Classroom 50 no escribimos el Summary: el runner ya
        # refleja alli release-body.md por su cuenta, y saldria dos veces.
        resumen = os.environ.get("GITHUB_STEP_SUMMARY")
        if resumen and not os.environ.get("CLASSROOM"):
            with open(resumen, "a", encoding="utf-8") as f:
                f.write(self.texto + "\n")


# ── result.json para Classroom 50 ──────────────────────────────────────────
# Contrato: schemas/result-v1.schema.json y la pagina Advanced-Autograding del
# wiki de foundation50/classroom50.
#
# El runner nos deja en el checkout del estudiante, con estas variables:
#   CLASSROOM, ASSIGNMENT, SUBMISSION_TAG, PAGES_BASE_URL, USERNAME/OWNER,
#   ASSIGNMENT_TYPE, COMMIT_URL, RELEASE_URL, REVIEW_URL y los GITHUB_*.
#
# Y despues de que salimos, SOBREESCRIBE cuatro campos con lo que el sabe y
# nosotros no podemos saber: owner, assignment_type, datetime (la fecha del
# commit calificado, invariante entre recalificaciones) y graded_at. Tambien
# pone submitted_by. Por eso aqui no se emiten graded_at ni submitted_by: no
# es que falten, es que no nos corresponden. El stub oficial hace lo mismo.
#
# score y max-score son ENTEROS, asi que la nota va sobre 100: 5.0 = 100.
TOTAL_CLASSROOM = 100


def _ahora():
    from datetime import datetime, timezone
    return datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")


def result_json(inf):
    """Solo escribe cuando corre bajo el runner, que es quien define CLASSROOM."""
    if not os.environ.get("CLASSROOM"):
        return None
    factor = TOTAL_CLASSROOM / 5.0
    tests = []
    for emoji, nombre, pts, tope in inf.criterios:
        techo = round(tope * factor)
        got = 0 if inf.descalificado else round(pts * factor)
        tests.append({
            "test-name": f"{emoji} {nombre}",
            "passed": got >= techo,
            "score": got,
            "max-score": techo,
            "message": inf.descalificado or f"{pts:.2f} de {tope:.1f} en la nota sobre 5.0",
        })
    amb = os.environ.get
    datos = {
        "schema": "classroom50/result/v1",
        "classroom": amb("CLASSROOM", ""),
        "assignment": amb("ASSIGNMENT", ""),
        "assignment_type": amb("ASSIGNMENT_TYPE") or "group",
        "owner": amb("OWNER") or amb("USERNAME", ""),
        "submission": amb("SUBMISSION_TAG", ""),
        "commit": amb("COMMIT_URL", ""),
        "release": amb("RELEASE_URL", ""),
        # REVIEW_URL no existe en runners viejos, y el esquema exige que no
        # vaya vacio: el wiki manda caer al commit.
        "review": amb("REVIEW_URL") or amb("COMMIT_URL", ""),
        # Lo pisa el runner con la fecha del commit calificado. Se pone algo
        # valido para que el archivo tambien sirva corriendolo a mano.
        "datetime": _ahora(),
        "score": sum(t["score"] for t in tests),
        "max-score": sum(t["max-score"] for t in tests),
        "tests": tests,
    }
    Path("result.json").write_text(
        json.dumps(datos, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    # El runner publica release-body.md como cuerpo de la release de la entrega:
    # es donde la pareja lee que fallo, sin tener que abrir el log de Actions.
    if getattr(inf, "texto", ""):
        Path("release-body.md").write_text(inf.texto + "\n", encoding="utf-8")
    salida = amb("GITHUB_OUTPUT")
    if salida:
        estado = "success" if datos["score"] == datos["max-score"] else "failure"
        # $GITHUB_OUTPUT es de una linea por clave: un salto colado adentro
        # rompe el parser. El runner hace la misma limpieza.
        resumen = (f"Nota tentativa {inf.nota():.1f}/5.0 "
                   f"({datos['score']}/{datos['max-score']} puntos)")
        resumen = resumen.replace("\n", " ").replace("\r", " ")
        with open(salida, "a", encoding="utf-8") as f:
            f.write(f"status={estado}\n")
            f.write(f"summary={resumen}\n")
    return datos


# ── 🔨 compila ─────────────────────────────────────────────────────────────
BANDERAS = ["-std=c++17", "-Wall", "-Wextra"]


def fuentes():
    return sorted((RAIZ / "src").glob("*.cpp"))


def compilar(inf, trabajo):
    fs = fuentes()
    if not fs:
        inf.criterio("compila", 0.0)
        inf.linea("no hay ningun .cpp en src/")
        return None
    binario = trabajo / "estelar"
    r = subprocess.run(["g++", *BANDERAS, "-o", str(binario), *map(str, fs)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        inf.criterio("compila", 0.0)
        inf.linea("NO COMPILA:")
        inf.linea(r.stderr.strip()[:2000])
        return None
    avisos = [l for l in r.stderr.splitlines() if "warning:" in l]
    if avisos:
        inf.criterio("compila", 0.25)
        inf.linea(f"compila, pero con {len(avisos)} advertencias:")
        inf.linea("\n".join(avisos[:15]))
    else:
        inf.criterio("compila", 0.5)
        inf.linea("compila sin advertencias")
    return binario


# ── 📄 carga los puzzles ───────────────────────────────────────────────────
def criterio_puzzles(inf, correr):
    puntos = 0.0
    for cfg in CASOS["puzzles"]:
        esperadas = cfg["esperadas"]
        salida, _ = correr(cfg["guion"])
        obtenidas = {norm(f"{k}={v}") for k, v in pares(salida)}
        aciertos = sum(1 for e in esperadas if norm(e) in obtenidas)
        puntos += cfg["peso"] * aciertos / len(esperadas)
        inf.linea(f"{cfg['nombre']}: {aciertos}/{len(esperadas)} lineas correctas")
        for e in esperadas:
            if norm(e) not in obtenidas:
                inf.linea(f"  falta: {e}")
        if aciertos < len(esperadas) and not salida.strip():
            inf.linea("  la opcion 1 no imprimio nada. Ojo: el calificador corre el")
            inf.linea("  programa desde otra carpeta, con una copia de datos/ al lado,")
            inf.linea("  asi que la ruta tiene que salir de lo que se teclea y no ser")
            inf.linea("  una ruta absoluta ni una que suba con '../'.")
    inf.criterio("puzzles", 0.6 * puntos)


# ── 🎮 juega ───────────────────────────────────────────────────────────────
def criterio_juega(inf, correr):
    puntos = 0.0
    for p in CASOS["juega"]:
        salida, _ = correr(p["guion"], p.get("previa"))
        vistos = valores(salida, "estado")
        esperados = p["estados"]
        if not vistos:
            inf.linea(f"  {p['nombre']}: no salio ni una linea 'estado='")
            continue
        if len(vistos) != len(esperados):
            inf.linea(f"  {p['nombre']}: {len(vistos)} lineas de estado, "
                      f"esperaba {len(esperados)}")

        buenos_campos = 0
        buenos_puntos = 0
        for n, esperado in enumerate(esperados):
            e = campos(esperado)
            o = campos(vistos[n]) if n < len(vistos) else []
            if len(o) >= 4 and [norm(x) for x in o[:4]] == [norm(x) for x in e[:4]]:
                buenos_campos += 1
            elif o:
                inf.linea(f"  {p['nombre']} turno {n}: esperaba "
                          f"{'|'.join(e[:4])} y obtuvo {'|'.join(o[:4])}")
            if len(o) >= 5 and norm(o[4]) == norm(e[4]):
                buenos_puntos += 1
        parcial = p["campos"] * buenos_campos / len(esperados)
        if p["puntos"]:
            parcial += p["puntos"] * buenos_puntos / len(esperados)
            if buenos_puntos < len(esperados):
                inf.linea(f"  {p['nombre']}: el puntaje cuadra en "
                          f"{buenos_puntos}/{len(esperados)} turnos")

        if "ganaste" in p:
            g = valores(salida, "ganaste")
            e = campos(p["ganaste"])
            if not g:
                inf.linea(f"  {p['nombre']}: no salio la linea 'ganaste='")
                parcial *= 0.85
            else:
                o = campos(g[-1])
                mal = [i for i in range(min(len(e), len(o)))
                       if norm(o[i]) != norm(e[i])]
                if mal or len(o) < len(e):
                    inf.linea(f"  {p['nombre']}: ganaste= esperaba "
                              f"{p['ganaste']} y obtuvo {g[-1]}")
                    parcial *= 0.85
        puntos += 0.9 * p["peso"] * parcial
    inf.criterio("juega", puntos)


# ── 🔍 verifica las reglas ─────────────────────────────────────────────────
def criterio_reglas(inf, correr):
    puntos = 0.0
    # Los casos de "no debe ganar" se califican de ultimos y solo cuentan si el
    # programa demostro que sabe ganar en algun lado. Sin esto, uno que nunca
    # canta victoria se lleva gratis el tablero casi-gana.
    reglas = sorted(CASOS["reglas"], key=lambda r: r.get("gana") is False)
    gano_alguna = False
    for r in reglas:
        salida, _ = correr(r["guion"], r.get("previa"))
        if "gana" in r:
            estados = valores(salida, "estado")
            # Sin una sola linea de estado no jugo nada, y "no gano" no puede
            # valer puntos: un programa vacio no gana ninguna partida.
            if not estados:
                inf.linea(f"  {r['nombre']}: no salio ni una linea 'estado='")
                continue
            gano = any(norm(campos(e)[0]) == "ganado" for e in estados if e)
            if r["gana"] and gano:
                puntos += r["peso"]
                gano_alguna = True
            elif r["gana"]:
                inf.linea(f"  {r['nombre']}: resolvio el puzzle entero y nunca "
                          "dijo 'ganado'")
            elif not gano and gano_alguna:
                puntos += r["peso"]
            elif not gano:
                inf.linea(f"  {r['nombre']}: no canta victoria aqui, pero "
                          "tampoco la canta cuando el puzzle si esta resuelto")
            else:
                inf.linea(f"  {r['nombre']}: dijo 'ganado' en un tablero que no "
                          "es solucion. Cuadran los margenes y la separacion, "
                          "pero hay cristales sin exactamente una capsula al lado.")
            continue
        vistos = [norm(v) for v in valores(salida, "aviso")]
        esperados = [norm(a) for a in r["avisos"]]
        # La secuencia se compara COMPLETA, no solo los avisos esperados: si
        # solo miraramos esos, un programa que imprima los seis de §2.4 de
        # corrido pasaria todos los casos sin jugar nada. Los motivos que no
        # son de §2.4 se ignoran, para no castigar un texto propio de mas.
        validos = {norm(a) for a in CASOS["avisosValidos"]}
        filtrados = [v for v in vistos if v in validos]
        aciertos = sum(1 for i, e in enumerate(esperados)
                       if i < len(filtrados) and filtrados[i] == e)
        if len(filtrados) > len(esperados):
            aciertos = 0          # avisos de mas: el caso no vale
        puntos += r["peso"] * aciertos / len(esperados)
        if aciertos < len(esperados):
            inf.linea(f"  {r['nombre']}: esperaba los avisos "
                      f"{' -> '.join(r['avisos'])} y obtuvo "
                      f"{' -> '.join(valores(salida, 'aviso')) or '(ninguno)'}")
    inf.criterio("reglas", 1.0 * puntos)


# ── 💾 escribe el binario ──────────────────────────────────────────────────
FECHA_RX = re.compile(rb"^\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}$")


def campo(texto, n):
    b = (texto or "").encode("utf-8")[:n]
    return b + bytes(n - len(b))


def archivo_esperado(spec):
    """El leaderboard que tendria que quedar, segun el formato del §6:
    la cabecera de 8 bytes y despues un bloque por puzzle."""
    out = MAGIA + bytes([VERSION, 0, len(spec["puzzles"]), TAM_MARCA])
    for nombre, filas in spec["puzzles"]:
        out += campo(nombre, LARGO_NOMBRE) + bytes([len(filas)])
        for jugador, puntaje, fecha in filas:
            out += campo(jugador, LARGO_NOMBRE)
            out += struct.pack("<i", puntaje)
            out += campo(fecha, LARGO_FECHA)
    return out


def criterio_bytes(inf, correr, trabajo):
    puntos = 0.0
    for a in CASOS["bytes"]:
        antes = b""
        if a.get("previa"):
            origen = FIJOS / "casos" / a["previa"]
            antes = origen.read_bytes() if origen.exists() else b""
        correr(a["guion"], a.get("previa"))
        ruta = trabajo / TABLA
        if not ruta.exists():
            inf.linea(f"  {a['nombre']}: no quedo ningun {TABLA}")
            continue
        real = ruta.read_bytes()
        # Sin esto, un programa que no escribe nada se llevaria los puntos de
        # las regiones que ya venian bien en el archivo que le dejamos puesto.
        if antes and real == antes:
            inf.linea(f"  {a['nombre']}: {TABLA} quedo igual que antes, "
                      "el programa no escribio nada")
            continue
        esperado = archivo_esperado(a["esperado"])

        # Los pesos se normalizan solos: asi se puede agregar o quitar una
        # region en casos.json sin recalcular las demas a mano.
        w_tam = a.get("pesoTamano", 0.15)
        total = w_tam + sum(r[3] for r in a["regiones"]) + sum(f[2] for f in a["fechas"])
        logrado = 0.0

        # El tamano cuenta. Sin esto, un archivo con basura pegada al final se
        # lleva todas las regiones intactas y no paga nada.
        if len(real) == a["tamano"]:
            logrado += w_tam
        else:
            inf.linea(f"  {a['nombre']}: pesa {len(real)} bytes, "
                      f"esperado {a['tamano']}")
        for nombre, ini, fin, w in a["regiones"]:
            if real[ini:fin] == esperado[ini:fin]:
                logrado += w
            else:
                inf.linea(f"  {a['nombre']} / {nombre}: esperado "
                          f"{esperado[ini:fin].hex(' ')} / obtenido "
                          f"{real[ini:fin].hex(' ')}")
        for ini, fin, w in a["fechas"]:
            trozo = real[ini:fin]
            if FECHA_RX.match(trozo):
                logrado += w
            else:
                inf.linea(f"  {a['nombre']} / fecha en [{ini},{fin}): esperaba "
                          f"'YYYY-MM-DD HH:MM:SS' y obtuvo {trozo!r}")
        puntos += a["peso"] * logrado / total
    inf.criterio("bytes", 0.8 * puntos)


# ── 🏆 ordena el leaderboard ───────────────────────────────────────────────
def criterio_tabla(inf, correr):
    puntos = 0.0
    for cfg in CASOS["tabla"]:
        salida, _ = correr(cfg["guion"], cfg.get("previa"))
        parcial = 0.0

        # El diagnostico del §6.2 vale la mitad del caso; las marcas, la otra.
        vistos = valores(salida, "tabla")
        esperado = cfg["diagnostico"]
        diagnostico_ok = bool(vistos) and tiene_palabras(vistos[0], esperado.split())
        if diagnostico_ok:
            parcial += 0.5
        else:
            inf.linea(f"  {cfg['nombre']}: esperaba 'tabla={esperado}' y obtuvo "
                      f"{(vistos[0] if vistos else '(ninguna linea tabla=)')!r}")

        vistas = valores(salida, "marca")
        esperadas = cfg["marcas"]
        if not esperadas:
            # Un archivo rechazado no puede dejar marcas cargadas. Pero "no
            # mostro marcas" solo vale si ademas lo diagnostico bien: un
            # programa que no imprime nada cumple lo primero sin hacer nada.
            if not vistas and diagnostico_ok:
                parcial += 0.5
            elif vistas:
                inf.linea(f"  {cfg['nombre']}: rechazo el archivo pero mostro "
                          f"{len(vistas)} marca(s)")
        else:
            aciertos = sum(1 for i, e in enumerate(esperadas)
                           if i < len(vistas) and norm(vistas[i]) == norm(e))
            if len(vistas) > len(esperadas):
                aciertos = 0
            parcial += 0.5 * aciertos / len(esperadas)
            if aciertos < len(esperadas):
                if not vistas:
                    inf.linea(f"  {cfg['nombre']}: no imprimio ninguna linea 'marca='")
                for i, e in enumerate(esperadas):
                    o = vistas[i] if i < len(vistas) else "<falta>"
                    if norm(o) != norm(e):
                        inf.linea(f"  {cfg['nombre']} / marca {i + 1}: esperaba "
                                  f"{e} y obtuvo {o}")
        puntos += cfg["peso"] * parcial
    inf.criterio("tabla", 0.5 * puntos)


# ── 🧹 memoria sana ────────────────────────────────────────────────────────
# Se corre con detect_leaks=0 a proposito: LeakSanitizer no existe en macOS y
# la nota tiene que dar lo mismo aqui que en GitHub. Lo que si se detecta en
# las dos partes es el desborde y el uso despues de delete, que es lo que se
# rompe cuando el tablero se pide con new[].
def criterio_memoria(inf, correr, trabajo):
    cfg = CASOS["memoria"]
    pesos = cfg["pesos"]
    fs = fuentes()
    puntos = 0.0

    # ── asan: desbordes y uso despues de delete ────────────────────────────
    binario = trabajo / "estelar_asan"
    # En GNU/Linux g++ trae AddressSanitizer; en macOS el g++ de nix no, y
    # clang++ si. Se prueban los dos antes de darse por vencido.
    fallo, listo = "", False
    for cc in ("g++", "clang++"):
        try:
            r = subprocess.run([cc, *BANDERAS, "-g", "-fsanitize=address",
                                "-o", str(binario), *map(str, fs)],
                               capture_output=True, text=True)
        except OSError:
            continue
        if r.returncode == 0:
            fallo, listo = "", True
            break
        fallo = r.stderr.strip()[:400]

    if fallo:
        # Compila limpio sin el sanitizer, pero con el no: eso es un error del
        # codigo del estudiante, no del entorno.
        inf.linea("  NO COMPILA con -fsanitize=address:")
        inf.linea("  " + fallo)
    elif not listo:
        puntos += pesos["asan"]
        inf.aviso.append("> [!NOTE]")
        inf.aviso.append("> **La mitad de 🧹 no se pudo medir aca**: ningun compilador "
                         "de esta maquina trae AddressSanitizer. En GitHub si se mide.")
    else:
        amb = {"ASAN_OPTIONS": "detect_leaks=0"}
        limpios = 0
        for g in cfg["guiones"]:
            _, err = correr(g, cfg.get("previa"), binario=binario, entorno=amb)
            if "AddressSanitizer" in err or "runtime error" in err:
                primera = next((l for l in err.splitlines()
                                if "ERROR" in l or "runtime error" in l),
                               err.strip()[:160])
                inf.linea(f"  {g}: {primera.strip()[:160]}")
            else:
                limpios += 1
        puntos += pesos["asan"] * limpios / len(cfg["guiones"])
        inf.linea(f"memoria: {limpios}/{len(cfg['guiones'])} guiones sin error de asan")

    # ── fugas: arreglos pedidos con new[] que nunca se devolvieron ──────────
    contador = AQUI / "fugas.cpp"
    if not contador.exists():
        puntos += pesos["fugas"]
        inf.linea("  falta calificador/fugas.cpp: no se midieron las fugas")
    else:
        binario = trabajo / "estelar_fugas"
        r = subprocess.run(["g++", *BANDERAS, "-o", str(binario),
                            *map(str, fs), str(contador)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            inf.linea("  no se pudo enlazar el contador de fugas:")
            inf.linea("  " + r.stderr.strip()[:300])
        else:
            limpios = 0
            for g in cfg["guiones"]:
                _, err = correr(g, cfg.get("previa"), binario=binario)
                m = re.search(r"FUGAS=(-?\d+)/(\d+)", err)
                if not m:
                    inf.linea(f"  {g}: el contador de fugas no reporto nada")
                elif int(m.group(1)) > 0:
                    inf.linea(f"  {g}: quedaron {m.group(1)} de {m.group(2)} "
                              "arreglos sin devolver. Falta un delete[].")
                else:
                    limpios += 1
            puntos += pesos["fugas"] * limpios / len(cfg["guiones"])
            inf.linea(f"fugas: {limpios}/{len(cfg['guiones'])} guiones sin arreglos sueltos")

    inf.criterio("memoria", 0.4 * puntos)


# ── 🚫 restricciones ───────────────────────────────────────────────────────
def sin_comentarios(texto):
    texto = re.sub(r"/\*.*?\*/", " ", texto, flags=re.S)
    return re.sub(r"//[^\n]*", " ", texto)


def criterio_restricciones(inf):
    codigo = {p: sin_comentarios(p.read_text(errors="ignore"))
              for p in fuentes()}
    todo = "\n".join(codigo.values())
    puntos, vistos = 0.3, set()
    sospechas = []
    for ruta, texto in codigo.items():
        # Esto NO descalifica solo. Ningun patron distingue de forma fiable
        # sizeof(Marca) de sizeof(uint8_t), y leer un campo suelto con &campo
        # y sizeof es legitimo. Un volcado de verdad lo caza 💾, porque el
        # relleno entre campos no cuadra con el formato del §6.
        for patron, nombre in CASOS["revisar"]:
            for m in re.finditer(patron, texto):
                linea = texto.count("\n", 0, m.start()) + 1
                sospechas.append(f"src/{ruta.name}:{linea} ({nombre})")
        for patron, nombre, costo in CASOS["prohibido"]:
            if re.search(patron, texto, re.M) and nombre not in vistos:
                vistos.add(nombre)
                puntos -= costo
                inf.linea(f"  prohibido en src/{ruta.name}: {nombre}")
    for patron, nombre, costo in CASOS["exigido"]:
        if not re.search(patron, todo, re.M):
            puntos -= costo
            inf.linea(f"  falta en src/: {nombre}")
    inf.criterio("restricciones", max(0.0, puntos))
    if sospechas:
        inf.aviso.append("> [!WARNING]")
        inf.aviso.append("> **Puede haber un volcado de `struct` al archivo** en "
                         + ", ".join(f"`{x}`" for x in sospechas[:6]) + ".")
        inf.aviso.append("> Escribir la estructura entera de un golpe es lo unico que el "
                         "proyecto existe para evitar (§9.2). Escribir o leer *un campo "
                         "suelto* con `&` y `sizeof` si es legitimo, asi que esto no "
                         "descuenta: lo miran el profesor y la monitora.")


# ── 🤖 cuanta IA declararon ────────────────────────────────────────────────
# No suma ni resta: es un espejo. Cuenta las lineas que ustedes marcaron con
# el bloque "AI Usage for:" del §9.3 sobre las lineas de codigo que
# escribieron (bytes.cpp y bytes.h no cuentan: esos vienen dados).
DADOS = {"bytes.cpp", "bytes.h"}
MARCA_IA = re.compile(r"^\s*//\s*AI Usage for\s*:", re.I)


def _sin_bloques(texto):
    """Vacia los comentarios /* */ pero deja los saltos de linea, para que la
    numeracion no se corra."""
    return re.sub(r"/\*.*?\*/",
                  lambda m: "\n" * m.group().count("\n"), texto, flags=re.S)


def _lineas_del_fragmento(lineas, desde):
    """Del bloque de comentario hacia abajo: si lo que sigue es una funcion,
    toda la funcion; si no, hasta la primera linea en blanco."""
    j = desde
    while j < len(lineas) and lineas[j].strip().startswith("//"):
        j += 1
    hay_llave = any("{" in l for l in lineas[j:j + 3])
    contadas, nivel, abierta, k = 0, 0, False, j
    while k < len(lineas):
        l = lineas[k]
        if not hay_llave and not l.strip():
            break
        if l.strip() and not l.strip().startswith("//"):
            contadas += 1
        if hay_llave:
            nivel += l.count("{") - l.count("}")
            if "{" in l:
                abierta = True
            if abierta and nivel <= 0:
                break
        k += 1
    return contadas, k + 1


def informe_ia(inf):
    total, ia, bloques = 0, 0, 0
    for ruta in sorted((RAIZ / "src").glob("*.cpp")) + sorted((RAIZ / "src").glob("*.h")):
        if ruta.name in DADOS:
            continue
        lineas = _sin_bloques(
            ruta.read_text(encoding="utf-8", errors="replace")).splitlines()
        total += sum(1 for l in lineas
                     if l.strip() and not l.strip().startswith("//"))
        n = 0
        while n < len(lineas):
            if MARCA_IA.match(lineas[n]):
                bloques += 1
                cuenta, n = _lineas_del_fragmento(lineas, n)
                ia += cuenta
            else:
                n += 1
    if total == 0:
        return
    ia = min(ia, total)
    pct = 100.0 * ia / total
    inf.aviso.append("> [!CAUTION]" if pct > 30 else "> [!NOTE]")
    inf.aviso.append(f"> **IA declarada: {pct:.0f}%** — {ia} de {total} lineas suyas, "
                     f"en {bloques} bloque(s) `AI Usage for:`.")
    if pct > 30:
        inf.aviso.append("> Pasa del 30% que permite el §9.3.")
    elif bloques == 0:
        inf.aviso.append("> Sin bloques declarados. Si usaron IA, hay que declararla: "
                         "sin declarar es fraude, no descuido.")
    inf.aviso.append("> Esto no suma ni resta en la nota: sale de lo que ustedes "
                     "declararon, y lo revisan el profesor y la monitora.")


# ── main ───────────────────────────────────────────────────────────────────
def main():
    inf = Informe()
    with tempfile.TemporaryDirectory() as tmp:
        trabajo = Path(tmp)
        if (FIJOS / "datos").is_dir():
            shutil.copytree(FIJOS / "datos", trabajo / "datos", dirs_exist_ok=True)
        else:
            inf.linea("falta la carpeta datos/")
        binario = compilar(inf, trabajo)
        if binario is None:
            for clave in ("puzzles", "juega", "reglas", "bytes", "tabla", "memoria"):
                inf.criterio(clave, 0.0)
            criterio_restricciones(inf)
            informe_ia(inf)
            inf.imprimir()
            result_json(inf)
            return 0
        correr = Programa(binario, trabajo, inf)
        correr("00_carga")                     # arranque en frio; no se califica
        criterio_puzzles(inf, correr)
        criterio_juega(inf, correr)
        criterio_reglas(inf, correr)
        criterio_bytes(inf, correr, trabajo)
        criterio_tabla(inf, correr)
        criterio_memoria(inf, correr, trabajo)
        criterio_restricciones(inf)
        informe_ia(inf)
        inf.imprimir()
        result_json(inf)
    return 0


if __name__ == "__main__":
    sys.exit(main())
