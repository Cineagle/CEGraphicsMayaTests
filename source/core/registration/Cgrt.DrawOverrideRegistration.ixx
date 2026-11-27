module;
#include <maya/MPxDrawOverride.h>
#include <maya/MTypeId.h>
#include <maya/MString.h>
#include <maya/MDrawRegistry.h>
#include <maya/MObject.h>

export module Cgrt.DrawOverrideRegistration;
export import std;


export namespace Cgrt
{
    template <typename T>
    concept DrawOverrideRegister = requires(const MObject& node) {
        { T::option } -> std::same_as<const std::string_view&>;
        { T::classification } -> std::same_as<const MString&>;
        { T::drawRegistrantId } -> std::same_as<const MString&>;
        { T::creator(node) } -> std::same_as<MPxDrawOverride*>;
    };


    template <typename T>
    concept DrawOverrideUnregister = requires {
        { T::option } -> std::same_as<const std::string_view&>;
        { T::classification } -> std::same_as<const MString&>;
        { T::drawRegistrantId } -> std::same_as<const MString&>;
    };


    template <typename T>
    concept MPxDrawOverrideBased = std::is_base_of_v<MPxDrawOverride, std::remove_cvref_t<T>>;


    template <typename T>
    class DrawOverrideRegistration {
    public:
        static std::pair<std::string_view, MStatus> registerOption()
            requires MPxDrawOverrideBased<T>;
        static std::pair<std::string_view, MStatus> unregisterOption()
            requires MPxDrawOverrideBased<T>;
    };
}

namespace Cgrt
{
    template <typename T>
    std::pair<std::string_view, MStatus> DrawOverrideRegistration<T>::registerOption() 
        requires MPxDrawOverrideBased<T>
    {
        if constexpr (DrawOverrideRegister<T>) {
            return {
                T::option,
                MDrawRegistry::registerDrawOverrideCreator(
                    T::classification,
                    T::drawRegistrantId,
                    T::creator
                )
            };
        }

        return { "Unknown", MStatus::kFailure };
    }

    template <typename T>
    std::pair<std::string_view, MStatus> DrawOverrideRegistration<T>::unregisterOption() 
        requires MPxDrawOverrideBased<T>
    {
        if constexpr (DrawOverrideUnregister<T>) {
            return {
                T::option,
                MDrawRegistry::deregisterDrawOverrideCreator(
                    T::classification,
                    T::drawRegistrantId
                )
            };
        }

        return { "Unknown", MStatus::kFailure };
    }
}