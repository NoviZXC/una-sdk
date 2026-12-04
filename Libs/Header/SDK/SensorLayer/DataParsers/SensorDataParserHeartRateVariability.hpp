/**
 ******************************************************************************
 * @file    SensorDataParserHeartRateVariability.hpp
 * @brief   SensorData parser for the HEART_RATE_VARIABILITY sensor
 ******************************************************************************
 */

#ifndef __SENSOR_DATA_PARSER_HEART_RATE_VARIABILITY_HPP
#define __SENSOR_DATA_PARSER_HEART_RATE_VARIABILITY_HPP

#include "SDK/SensorLayer/SensorDataView.hpp"

#include <cstdint>

namespace SDK
{
    namespace SensorDataParser
    {
        /**
         * @brief Helper class to parse one finished heart-rate-variability window.
         *
         * While a consumer holds the sensor, the optical sensor runs its
         * beat-to-beat profile instead of the heart-rate one, and one sample
         * is published per 3-minute window, summarising the beat-to-beat
         * (R-R) intervals measured during it. Disconnecting drops a window
         * cut short.
         * A window spoiled by movement is published with VALID = 0.
         *
         * Expected data layout:
         * - [0] float RMSSD, ms
         * - [1] float SDNN, ms
         * - [2] float mean R-R interval, ms
         * - [3] float share of intervals kept after artefact rejection, %
         * - [4] u32   valid: 1 when enough clean beats were measured
         */
        class HeartRateVariability
        {
        public:
            enum Field : uint8_t {
                RMSSD = 0,  ///< Root mean square of successive differences, ms (float)
                SDNN,       ///< Standard deviation of the intervals, ms (float)
                MEAN_RR,    ///< Mean R-R interval, ms (float)
                KEPT_PCT,   ///< Intervals kept after artefact rejection, % (float)
                VALID,      ///< 1 if the window had enough clean beats (u32)
                COUNT       ///< Total number of fields
            };

            HeartRateVariability(const SDK::Sensor::DataView view) : mData(view) {}

            bool isDataValid() const
            {
                return (mData.getFieldCount() == Field::COUNT);
            }

            /// True when the window had enough clean beats to trust the numbers.
            bool isWindowValid() const
            {
                return isDataValid() && (mData.u[Field::VALID] != 0u);
            }

            float getRmssd() const   { return isDataValid() ? mData.f[Field::RMSSD]    : 0.f; }
            float getSdnn() const    { return isDataValid() ? mData.f[Field::SDNN]     : 0.f; }
            float getMeanRr() const  { return isDataValid() ? mData.f[Field::MEAN_RR]  : 0.f; }
            float getKeptPct() const { return isDataValid() ? mData.f[Field::KEPT_PCT] : 0.f; }

            uint32_t getTimestamp() const
            {
                return isDataValid() ? mData.getTimestamp() : 0;
            }

            uint64_t getTimestampUs() const
            {
                return isDataValid() ? mData.getTimestampUs() : 0;
            }

            static constexpr uint8_t getFieldsNumber()
            {
                return Field::COUNT;
            }

        private:
            const SDK::Sensor::DataView mData;
        }; /* class HeartRateVariability */
    }; /* namespace SensorDataParser */

} /* namespace SDK */

#endif /* __SENSOR_DATA_PARSER_HEART_RATE_VARIABILITY_HPP */
