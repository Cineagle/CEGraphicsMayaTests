module;
#include <maya/MGlobal.h>

export module Cgrt.Registration;
import Cgrt.CatmullRom;
import std;


export namespace Cgrt
{
    template<typename... Elements>
    class OptionsList {};


    class Registration {
    private:
        using RegisterOptions = std::vector<std::pair<std::string_view, MStatus>>;
        enum class RegisterType { Registration, Deregistration };
    public:
        template <typename List>
        static MStatus registerOptions(const List& optionsList, MFnPlugin& pluginFn);

        template <typename List>
        static MStatus unregisterOptions(const List& optionsList, MFnPlugin& pluginFn);
    private:
        static MStatus checkStatus(const RegisterType registerType, const RegisterOptions& options);
    public:
        static constexpr OptionsList<
            CatmullRom,
            CatmullRomDraw
        > optionsList;
    };
}

namespace Cgrt
{
    template <typename List>
    MStatus Registration::registerOptions(const List& optionsList, MFnPlugin& pluginFn) {
        RegisterOptions options;
        
        const auto unpacker = [&]<typename... Elements>(const OptionsList<Elements...>&) {

            const auto registerOption = [&]<typename T>() {
                if constexpr (requires {{ T::registerOption(pluginFn) } ->
                    std::same_as<std::pair<std::string_view, MStatus>>; })
                {
                    (options.push_back(T::registerOption(pluginFn)));
                }
                else {
                    (options.push_back(T::registerOption()));
                }
            };

            (registerOption.operator()<Elements>(), ...);
        };

        unpacker(optionsList);

        return Registration::checkStatus(RegisterType::Registration, options);
    }

    template <typename List>
    MStatus Registration::unregisterOptions(const List& optionsList, MFnPlugin& pluginFn) {
        RegisterOptions options;

        const auto unpacker = [&]<typename... Elements>(const OptionsList<Elements...>&) {

            const auto freeResources = [&]<typename T>() {
                if constexpr (requires {{ T::freeResources() } -> std::same_as<void>; }) {
                    T::freeResources();
                }
            };

            (freeResources.operator()<Elements>(), ...);

            const auto unregisterOption = [&]<typename T>() {
                if constexpr (requires {{ T::unregisterOption(pluginFn) } ->
                    std::same_as<std::pair<std::string_view, MStatus>>; })
                {
                    (options.push_back(T::unregisterOption(pluginFn)));
                }
                else {
                    (options.push_back(T::unregisterOption()));
                }
            };

            (unregisterOption.operator()<Elements>(), ...);
        };

        unpacker(optionsList);

        return Registration::checkStatus(RegisterType::Deregistration, options);
    }

    MStatus Registration::checkStatus(
        const RegisterType registerType,
        const RegisterOptions& options) 
    {
        MStatus result;

        for (const auto& [option, st] : options) {
            MString msg;

            if (st == MStatus::kSuccess) {
                msg += "SUCCESS";
            }
            else {
                msg += "ERROR";
                result = MStatus::kFailure;
            }

            registerType == RegisterType::Registration ?
                msg += " registration" :
                msg += " deregistration";

            msg += " for `";
            msg += option.data();
            msg += "`.";

            MGlobal::displayInfo(msg);
        }

        return result;
    }
}