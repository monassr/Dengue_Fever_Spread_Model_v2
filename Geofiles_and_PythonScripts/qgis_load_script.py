# Please set this to the absolute path to your local copy of the repo, below is a placeholder 
absolute_path = r"\\wsl$\Ubuntu-20.04\home\mnassr\Dengue_Fever_Spread_Model_v2"

relative_path = r"\simulation results\dengue_spatiotemporal.geojson"
GEOJSON_PATH = absolute_path + relative_path

from qgis.core import (
    QgsClassificationQuantile,
    QgsGraduatedSymbolRenderer,
    QgsProject,
    QgsStyle,
    QgsUnitTypes,
    QgsVectorLayer,
    QgsVectorLayerTemporalProperties,
)

LAYER_NAME = "dengue_spatiotemporal"

proj = QgsProject.instance()


for old in proj.mapLayersByName(LAYER_NAME):
    proj.removeMapLayer(old.id())


layer = QgsVectorLayer(GEOJSON_PATH, LAYER_NAME, "ogr")
if not layer.isValid():
    raise RuntimeError(f"Failed to load layer from {GEOJSON_PATH}")
proj.addMapLayer(layer)


tprops = layer.temporalProperties()
tprops.setIsActive(True)
tprops.setMode(
    QgsVectorLayerTemporalProperties.ModeFeatureDateTimeInstantFromField
)
tprops.setStartField("date")
tprops.setFixedDuration(1)
tprops.setDurationUnits(QgsUnitTypes.TemporalDays)


renderer = QgsGraduatedSymbolRenderer()
renderer.setClassAttribute("I_per100k")
renderer.setClassificationMethod(QgsClassificationQuantile())

ramp = QgsStyle.defaultStyle().colorRamp("Reds")
if ramp is not None:
    renderer.updateColorRamp(ramp)

renderer.updateClasses(layer, 5)
layer.setRenderer(renderer)
layer.triggerRepaint()

print(f"loaded {layer.featureCount()} features")
print("temporal field = 'date', step = 1 day")
print("open Temporal Controller (clock icon) and press play")
