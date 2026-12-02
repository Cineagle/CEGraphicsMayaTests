#include <maya/MFnPlugin.h>
#include <maya/MStatus.h>
#include <maya/MObject.h>

import Cgrt.Registration;
import std;


MStatus initializePlugin(MObject obj) {
    MFnPlugin pluginFn{ obj, "CatmullRom", "1.0", "2027.1" };
    return Cgrt::Registration::registerOptions(Cgrt::Registration::optionsList, pluginFn);
}

MStatus uninitializePlugin(MObject obj) {
    MFnPlugin pluginFn{ obj };
    return Cgrt::Registration::unregisterOptions(Cgrt::Registration::optionsList, pluginFn);
}