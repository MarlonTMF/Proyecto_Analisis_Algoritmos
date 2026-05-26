import json

def md(source):
    return {"cell_type":"markdown","metadata":{},"source":source}

def code(source):
    return {"cell_type":"code","execution_count":None,"metadata":{},"outputs":[],"source":source}

cells = []

# ===================== SECCION 1: TITULO =====================
cells.append(md([
    "# 🛫 Limpieza de Datos — Aeropuertos y Rutas Aéreas\n",
    "\n",
    "**Proyecto de Análisis de Algoritmos**\n",
    "\n",
    "Este notebook realiza la **limpieza exhaustiva** de dos archivos del dataset OpenFlights:\n",
    "- `airports.dat` — Información de aeropuertos a nivel mundial\n",
    "- `routes.dat` — Rutas aéreas entre aeropuertos\n",
    "\n",
    "### Problemas identificados en los datos crudos:\n",
    "1. **Valores nulos** marcados como `\\N` (convención de OpenFlights)\n",
    "2. **Filas vacías** que deben eliminarse\n",
    "3. **Comillas y comas internas** en campos de texto\n",
    "4. **Rutas duplicadas** entre pares de aeropuertos (misma ruta operada por múltiples aerolíneas)\n",
    "\n",
    "---"
]))

# ===================== SECCION 2: IMPORTS =====================
cells.append(md([
    "## 📦 Fase 0 — Importación de Librerías\n",
    "\n",
    "Usamos **pandas** para manipulación tabular y **numpy** para operaciones numéricas."
]))

cells.append(code([
    "import pandas as pd\n",
    "import numpy as np\n",
    "\n",
    "pd.set_option('display.max_columns', None)\n",
    "pd.set_option('display.width', 120)\n",
    "print('Librerías cargadas correctamente ✅')"
]))

# ===================== SECCION 3: CARGA AIRPORTS =====================
cells.append(md([
    "---\n",
    "## 📂 Fase 1 — Carga de Datos Crudos\n",
    "\n",
    "### 1.1 Carga de `airports.dat`\n",
    "\n",
    "El archivo **no tiene encabezados**. Asignamos nombres según la documentación de OpenFlights:\n",
    "\n",
    "| Índice | Campo | Descripción |\n",
    "|--------|-------|-------------|\n",
    "| 0 | ID | Identificador único de OpenFlights |\n",
    "| 1 | Nombre | Nombre completo del aeropuerto |\n",
    "| 2 | Ciudad | Ciudad a la que sirve |\n",
    "| 3 | País | País donde se ubica |\n",
    "| 4 | IATA | Código de 3 letras (ej. VVI) |\n",
    "| 5 | ICAO | Código de 4 letras (ej. SLVR) |\n",
    "| 6 | Latitud | Decimal (Norte +, Sur -) |\n",
    "| 7 | Longitud | Decimal (Este +, Oeste -) |\n",
    "| 8 | Altitud | Altitud en pies |\n",
    "| 9 | UTC_Offset | Desfase horario UTC |\n",
    "| 10 | DST | Zona horaria de verano |\n",
    "| 11 | Timezone | Zona horaria Olson |\n",
    "| 12 | Tipo | Tipo de estación |\n",
    "| 13 | Fuente | Fuente de los datos |\n",
    "\n",
    "> **Nota:** Usamos `na_values='\\\\N'` para que pandas reconozca `\\N` como valor nulo automáticamente.\n",
    "> También `quoting=csv.QUOTE_ALL` para manejar comillas internas."
]))

cells.append(code([
    "import csv\n",
    "\n",
    "cols_airports = [\n",
    "    'ID', 'Nombre', 'Ciudad', 'Pais', 'IATA', 'ICAO',\n",
    "    'Latitud', 'Longitud', 'Altitud', 'UTC_Offset',\n",
    "    'DST', 'Timezone', 'Tipo', 'Fuente'\n",
    "]\n",
    "\n",
    "df_airports_raw = pd.read_csv(\n",
    "    'airports.dat',\n",
    "    header=None,\n",
    "    names=cols_airports,\n",
    "    na_values='\\\\N',\n",
    "    quoting=csv.QUOTE_ALL,\n",
    "    encoding='utf-8',\n",
    "    skip_blank_lines=True\n",
    ")\n",
    "\n",
    "print(f'Filas cargadas: {len(df_airports_raw)}')\n",
    "print(f'Columnas: {df_airports_raw.shape[1]}')\n",
    "df_airports_raw.head()"
]))

# ===================== SECCION 4: CARGA ROUTES =====================
cells.append(md([
    "### 1.2 Carga de `routes.dat`\n",
    "\n",
    "| Índice | Campo | Descripción |\n",
    "|--------|-------|-------------|\n",
    "| 0 | Aerolinea | Código IATA/ICAO de la aerolínea |\n",
    "| 1 | ID_Aerolinea | ID único de la aerolínea en OpenFlights |\n",
    "| 2 | Origen_IATA | Código IATA del aeropuerto de salida |\n",
    "| 3 | ID_Origen | ID del aeropuerto de salida |\n",
    "| 4 | Destino_IATA | Código IATA del aeropuerto de llegada |\n",
    "| 5 | ID_Destino | ID del aeropuerto de llegada |\n",
    "| 6 | Codeshare | 'Y' si es operado por otra aerolínea |\n",
    "| 7 | Paradas | Número de escalas (0 = directo) |\n",
    "| 8 | Equipo | Tipo de aeronave |"
]))

cells.append(code([
    "cols_routes = [\n",
    "    'Aerolinea', 'ID_Aerolinea', 'Origen_IATA', 'ID_Origen',\n",
    "    'Destino_IATA', 'ID_Destino', 'Codeshare', 'Paradas', 'Equipo'\n",
    "]\n",
    "\n",
    "df_routes_raw = pd.read_csv(\n",
    "    'routes.dat',\n",
    "    header=None,\n",
    "    names=cols_routes,\n",
    "    na_values='\\\\N',\n",
    "    encoding='utf-8',\n",
    "    skip_blank_lines=True\n",
    ")\n",
    "\n",
    "print(f'Filas cargadas: {len(df_routes_raw)}')\n",
    "print(f'Columnas: {df_routes_raw.shape[1]}')\n",
    "df_routes_raw.head()"
]))

# ===================== SECCION 5: EXPLORACION =====================
cells.append(md([
    "---\n",
    "## 🔍 Fase 2 — Exploración Inicial de los Datos Crudos\n",
    "\n",
    "Antes de limpiar, necesitamos **entender el estado actual** de los datos:\n",
    "- ¿Cuántos valores nulos hay por columna?\n",
    "- ¿Qué tipos de datos tiene cada columna?\n",
    "- ¿Hay filas completamente vacías?"
]))

cells.append(md(["### 2.1 Información general de `airports.dat`"]))

cells.append(code([
    "print('='*60)\n",
    "print('INFORMACIÓN DE airports.dat')\n",
    "print('='*60)\n",
    "df_airports_raw.info()\n",
    "print('\\n--- Valores nulos por columna ---')\n",
    "nulos_airports = df_airports_raw.isnull().sum()\n",
    "print(nulos_airports[nulos_airports > 0])\n",
    "print(f'\\nTotal de filas con al menos un nulo: {df_airports_raw.isnull().any(axis=1).sum()}')\n",
    "print(f'Filas completamente vacías: {df_airports_raw.isna().all(axis=1).sum()}')"
]))

cells.append(md(["### 2.2 Información general de `routes.dat`"]))

cells.append(code([
    "print('='*60)\n",
    "print('INFORMACIÓN DE routes.dat')\n",
    "print('='*60)\n",
    "df_routes_raw.info()\n",
    "print('\\n--- Valores nulos por columna ---')\n",
    "nulos_routes = df_routes_raw.isnull().sum()\n",
    "print(nulos_routes[nulos_routes > 0])\n",
    "print(f'\\nTotal de filas con al menos un nulo: {df_routes_raw.isnull().any(axis=1).sum()}')\n",
    "print(f'Filas completamente vacías: {df_routes_raw.isna().all(axis=1).sum()}')"
]))

cells.append(md([
    "### 2.3 Muestra de filas con valores `\\N` (ahora NaN)\n",
    "\n",
    "Verifiquemos que `\\N` fue correctamente interpretado como `NaN`:"
]))

cells.append(code([
    "print('--- Aeropuertos con IATA nulo (era \\\\N) ---')\n",
    "df_airports_raw[df_airports_raw['IATA'].isna()].head()"
]))

cells.append(code([
    "print('--- Rutas con ID_Destino nulo (era \\\\N) ---')\n",
    "df_routes_raw[df_routes_raw['ID_Destino'].isna()].head()"
]))

# ===================== SECCION 6: LIMPIEZA AIRPORTS =====================
cells.append(md([
    "---\n",
    "## 🧹 Fase 3 — Limpieza de `airports.dat`\n",
    "\n",
    "### Estrategia de limpieza:\n",
    "1. **Eliminar filas completamente vacías**\n",
    "2. **Eliminar aeropuertos sin ID** (campo clave para el grafo)\n",
    "3. **Tratar los `\\N`/NaN en IATA e ICAO** — Los dejamos como NaN (no todos los aeropuertos tienen código IATA)\n",
    "4. **Limpiar comillas residuales** en campos de texto\n",
    "5. **Convertir tipos de datos** (ID a entero, coordenadas a float)\n",
    "6. **Eliminar duplicados por ID**"
]))

cells.append(md(["### 3.1 Eliminar filas completamente vacías"]))

cells.append(code([
    "antes = len(df_airports_raw)\n",
    "df_airports = df_airports_raw.dropna(how='all').copy()\n",
    "despues = len(df_airports)\n",
    "print(f'Filas antes: {antes}')\n",
    "print(f'Filas después: {despues}')\n",
    "print(f'Filas vacías eliminadas: {antes - despues}')"
]))

cells.append(md([
    "### 3.2 Eliminar aeropuertos sin ID válido\n",
    "\n",
    "El campo **ID** es la clave primaria que conecta los nodos del grafo. Sin ID, el aeropuerto es inútil."
]))

cells.append(code([
    "antes = len(df_airports)\n",
    "df_airports = df_airports.dropna(subset=['ID'])\n",
    "df_airports['ID'] = df_airports['ID'].astype(int)\n",
    "despues = len(df_airports)\n",
    "print(f'Filas antes: {antes}')\n",
    "print(f'Filas después: {despues}')\n",
    "print(f'Aeropuertos sin ID eliminados: {antes - despues}')"
]))

cells.append(md([
    "### 3.3 Limpiar comillas residuales en campos de texto\n",
    "\n",
    "Algunos nombres de aeropuertos/ciudades tienen comillas dobles internas.\n",
    "Las eliminamos para evitar problemas en procesamientos futuros."
]))

cells.append(code([
    "text_cols = ['Nombre', 'Ciudad', 'Pais']\n",
    "for col in text_cols:\n",
    "    df_airports[col] = df_airports[col].astype(str).str.replace('\"', '', regex=False).str.strip()\n",
    "\n",
    "print('Comillas limpiadas en columnas:', text_cols)\n",
    "df_airports[text_cols].head()"
]))

cells.append(md([
    "### 3.4 Eliminar duplicados por ID\n",
    "\n",
    "Cada aeropuerto debe tener un ID único. Si hay duplicados, nos quedamos con la **primera aparición**."
]))

cells.append(code([
    "antes = len(df_airports)\n",
    "df_airports = df_airports.drop_duplicates(subset=['ID'], keep='first')\n",
    "despues = len(df_airports)\n",
    "print(f'Filas antes: {antes}')\n",
    "print(f'Filas después: {despues}')\n",
    "print(f'Duplicados eliminados: {antes - despues}')"
]))

cells.append(md([
    "### 3.5 Validar coordenadas geográficas\n",
    "\n",
    "- Latitud debe estar entre **-90° y 90°**\n",
    "- Longitud debe estar entre **-180° y 180°**"
]))

cells.append(code([
    "# Convertir a numérico\n",
    "df_airports['Latitud'] = pd.to_numeric(df_airports['Latitud'], errors='coerce')\n",
    "df_airports['Longitud'] = pd.to_numeric(df_airports['Longitud'], errors='coerce')\n",
    "\n",
    "invalidos_lat = ((df_airports['Latitud'] < -90) | (df_airports['Latitud'] > 90)).sum()\n",
    "invalidos_lon = ((df_airports['Longitud'] < -180) | (df_airports['Longitud'] > 180)).sum()\n",
    "\n",
    "print(f'Latitudes fuera de rango: {invalidos_lat}')\n",
    "print(f'Longitudes fuera de rango: {invalidos_lon}')\n",
    "\n",
    "# Eliminar coordenadas inválidas\n",
    "antes = len(df_airports)\n",
    "df_airports = df_airports[\n",
    "    (df_airports['Latitud'].between(-90, 90)) &\n",
    "    (df_airports['Longitud'].between(-180, 180))\n",
    "]\n",
    "print(f'Filas eliminadas por coordenadas inválidas: {antes - len(df_airports)}')"
]))

cells.append(md([
    "### 3.6 Resumen de limpieza de aeropuertos"
]))

cells.append(code([
    "print('='*60)\n",
    "print('RESUMEN FINAL — airports.dat')\n",
    "print('='*60)\n",
    "print(f'Filas originales:  {len(df_airports_raw)}')\n",
    "print(f'Filas limpias:     {len(df_airports)}')\n",
    "print(f'Filas eliminadas:  {len(df_airports_raw) - len(df_airports)}')\n",
    "print(f'\\nNulos restantes por columna:')\n",
    "rest = df_airports.isnull().sum()\n",
    "print(rest[rest > 0])\n",
    "print(f'\\nTipos de datos:')\n",
    "print(df_airports.dtypes)\n",
    "df_airports.head()"
]))

# ===================== SECCION 7: LIMPIEZA ROUTES =====================
cells.append(md([
    "---\n",
    "## 🧹 Fase 4 — Limpieza de `routes.dat`\n",
    "\n",
    "### Estrategia de limpieza:\n",
    "1. **Eliminar filas completamente vacías**\n",
    "2. **Eliminar rutas sin ID_Origen o ID_Destino** (campos clave para las aristas del grafo)\n",
    "3. **Convertir IDs a entero**\n",
    "4. **Eliminar rutas duplicadas** entre el mismo par Origen→Destino (quedarnos con la primera aparición, sin preferir una aerolínea sobre otra)\n",
    "5. **Validar que los IDs de aeropuertos existan** en el dataset limpio de aeropuertos"
]))

cells.append(md(["### 4.1 Eliminar filas completamente vacías"]))

cells.append(code([
    "antes = len(df_routes_raw)\n",
    "df_routes = df_routes_raw.dropna(how='all').copy()\n",
    "despues = len(df_routes)\n",
    "print(f'Filas antes: {antes}')\n",
    "print(f'Filas después: {despues}')\n",
    "print(f'Filas vacías eliminadas: {antes - despues}')"
]))

cells.append(md([
    "### 4.2 Eliminar rutas sin ID_Origen o ID_Destino\n",
    "\n",
    "Los campos `ID_Origen` e `ID_Destino` son **cruciales** para construir las aristas del grafo.\n",
    "Sin ellos, la ruta no puede conectarse a ningún nodo."
]))

cells.append(code([
    "antes = len(df_routes)\n",
    "df_routes = df_routes.dropna(subset=['ID_Origen', 'ID_Destino'])\n",
    "despues = len(df_routes)\n",
    "print(f'Filas antes: {antes}')\n",
    "print(f'Filas después: {despues}')\n",
    "print(f'Rutas sin IDs eliminadas: {antes - despues}')"
]))

cells.append(md([
    "### 4.3 Convertir IDs a entero\n",
    "\n",
    "Los IDs deben ser numéricos enteros para hacer joins y búsquedas eficientes."
]))

cells.append(code([
    "df_routes['ID_Origen'] = df_routes['ID_Origen'].astype(int)\n",
    "df_routes['ID_Destino'] = df_routes['ID_Destino'].astype(int)\n",
    "\n",
    "# Convertir ID_Aerolinea si es posible\n",
    "df_routes['ID_Aerolinea'] = pd.to_numeric(df_routes['ID_Aerolinea'], errors='coerce')\n",
    "\n",
    "print('Tipos de datos actualizados:')\n",
    "print(df_routes[['ID_Origen', 'ID_Destino', 'ID_Aerolinea']].dtypes)\n",
    "df_routes.head()"
]))

cells.append(md([
    "### 4.4 Eliminar rutas duplicadas (misma ruta, diferentes aerolíneas)\n",
    "\n",
    "**Regla:** Si hay vuelos de A→B operados por múltiples aerolíneas, nos quedamos **solo con la primera aparición**.\n",
    "No escogemos una aerolínea sobre otra; simplemente conservamos la que aparece primero en el archivo.\n",
    "\n",
    "Una ruta duplicada se define por el par `(ID_Origen, ID_Destino)`."
]))

cells.append(code([
    "antes = len(df_routes)\n",
    "print(f'Rutas totales antes: {antes}')\n",
    "\n",
    "# Contar cuántas aerolíneas operan la misma ruta\n",
    "rutas_por_par = df_routes.groupby(['ID_Origen', 'ID_Destino']).size()\n",
    "print(f'Pares únicos Origen→Destino: {len(rutas_por_par)}')\n",
    "print(f'Pares con más de una aerolínea: {(rutas_por_par > 1).sum()}')\n",
    "print(f'\\nDistribución de aerolíneas por ruta:')\n",
    "print(rutas_por_par.describe())"
]))

cells.append(code([
    "# Eliminamos duplicados: nos quedamos con la PRIMERA aparición\n",
    "df_routes = df_routes.drop_duplicates(subset=['ID_Origen', 'ID_Destino'], keep='first')\n",
    "despues = len(df_routes)\n",
    "\n",
    "print(f'Rutas antes: {antes}')\n",
    "print(f'Rutas después (únicas por par): {despues}')\n",
    "print(f'Rutas duplicadas eliminadas: {antes - despues}')"
]))

cells.append(md([
    "### 4.5 Validar que los IDs de aeropuertos existan\n",
    "\n",
    "Verificamos que tanto `ID_Origen` como `ID_Destino` correspondan a aeropuertos\n",
    "que existen en nuestro dataset limpio de aeropuertos. Esto garantiza la **integridad referencial** del grafo."
]))

cells.append(code([
    "ids_validos = set(df_airports['ID'].values)\n",
    "\n",
    "antes = len(df_routes)\n",
    "df_routes = df_routes[\n",
    "    df_routes['ID_Origen'].isin(ids_validos) &\n",
    "    df_routes['ID_Destino'].isin(ids_validos)\n",
    "]\n",
    "despues = len(df_routes)\n",
    "\n",
    "print(f'Rutas antes: {antes}')\n",
    "print(f'Rutas después (con IDs válidos): {despues}')\n",
    "print(f'Rutas con aeropuertos inexistentes eliminadas: {antes - despues}')"
]))

cells.append(md(["### 4.6 Resumen de limpieza de rutas"]))

cells.append(code([
    "print('='*60)\n",
    "print('RESUMEN FINAL — routes.dat')\n",
    "print('='*60)\n",
    "print(f'Filas originales:  {len(df_routes_raw)}')\n",
    "print(f'Filas limpias:     {len(df_routes)}')\n",
    "print(f'Filas eliminadas:  {len(df_routes_raw) - len(df_routes)}')\n",
    "print(f'\\nNulos restantes por columna:')\n",
    "rest = df_routes.isnull().sum()\n",
    "print(rest[rest > 0])\n",
    "df_routes.head()"
]))

# ===================== SECCION 8: RESUMEN GLOBAL =====================
cells.append(md([
    "---\n",
    "## 📊 Fase 5 — Resumen Global de la Limpieza\n",
    "\n",
    "Comparación final entre los datos crudos y los datos limpios."
]))

cells.append(code([
    "print('╔' + '═'*58 + '╗')\n",
    "print('║' + ' RESUMEN GLOBAL DE LIMPIEZA '.center(58) + '║')\n",
    "print('╠' + '═'*58 + '╣')\n",
    "print('║' + ' AEROPUERTOS (airports.dat)'.ljust(58) + '║')\n",
    "print('║' + f'   Originales: {len(df_airports_raw)}'.ljust(58) + '║')\n",
    "print('║' + f'   Limpios:    {len(df_airports)}'.ljust(58) + '║')\n",
    "print('║' + f'   Eliminados: {len(df_airports_raw) - len(df_airports)}'.ljust(58) + '║')\n",
    "print('╠' + '═'*58 + '╣')\n",
    "print('║' + ' RUTAS (routes.dat)'.ljust(58) + '║')\n",
    "print('║' + f'   Originales: {len(df_routes_raw)}'.ljust(58) + '║')\n",
    "print('║' + f'   Limpias:    {len(df_routes)}'.ljust(58) + '║')\n",
    "print('║' + f'   Eliminadas: {len(df_routes_raw) - len(df_routes)}'.ljust(58) + '║')\n",
    "print('╚' + '═'*58 + '╝')"
]))

# ===================== SECCION 9: EXPORTAR =====================
cells.append(md([
    "---\n",
    "## 💾 Fase 6 — Exportar Datos Limpios\n",
    "\n",
    "Guardamos los DataFrames limpios en archivos CSV para uso posterior en el proyecto."
]))

cells.append(code([
    "df_airports.to_csv('airports_clean.csv', index=False, encoding='utf-8')\n",
    "df_routes.to_csv('routes_clean.csv', index=False, encoding='utf-8')\n",
    "\n",
    "print('✅ Archivos exportados:')\n",
    "print('   → airports_clean.csv')\n",
    "print('   → routes_clean.csv')\n",
    "print(f'\\n   Aeropuertos limpios: {len(df_airports)} filas')\n",
    "print(f'   Rutas limpias:       {len(df_routes)} filas')"
]))

cells.append(md([
    "---\n",
    "## ✅ Limpieza Completada\n",
    "\n",
    "Los datos están listos para la siguiente fase del proyecto.\n",
    "\n",
    "### Acciones realizadas:\n",
    "- ✅ Valores `\\N` convertidos a `NaN` y tratados apropiadamente\n",
    "- ✅ Filas vacías eliminadas\n",
    "- ✅ Comillas internas limpiadas\n",
    "- ✅ IDs convertidos a tipo entero\n",
    "- ✅ Coordenadas geográficas validadas\n",
    "- ✅ Rutas duplicadas eliminadas (primera aparición conservada)\n",
    "- ✅ Integridad referencial verificada\n",
    "- ✅ Datos exportados a CSV"
]))

# ===================== ESCRIBIR NOTEBOOK =====================
nb = {
    "nbformat": 4,
    "nbformat_minor": 5,
    "metadata": {
        "kernelspec": {
            "display_name": "Python 3",
            "language": "python",
            "name": "python3"
        },
        "language_info": {
            "name": "python",
            "version": "3.12.10"
        }
    },
    "cells": cells
}

with open('limpieza_Aerolineas.ipynb', 'w', encoding='utf-8') as f:
    json.dump(nb, f, ensure_ascii=False, indent=1)

print(f'Notebook generado con {len(cells)} celdas ✅')
