#include "myproject/core.hpp"
#include <Eigen/QR>
#include <cmath>
#include <fmt/format.h>
#include <stdexcept>
#include <tinyxml2.h>
#include <tl/expected.hpp>

namespace myproject {

    static tl::expected<LinearFit, const char*> try_fit_line(std::span<const Sample> samples)
    {
        if (samples.size() < 2) {
            return tl::make_unexpected("at least two samples are required");
        }

        const auto count = static_cast<Eigen::Index>(samples.size());
        Eigen::MatrixXd design(count, 2);
        Eigen::VectorXd values(count);
        for (Eigen::Index row = 0; row < count; ++row) {
            const auto& sample = samples[static_cast<std::size_t>(row)];
            if (!std::isfinite(sample.x) || !std::isfinite(sample.y)) {
                return tl::make_unexpected("sample coordinates must be finite");
            }
            design(row, 0) = sample.x;
            design(row, 1) = 1.0;
            values(row) = sample.y;
        }

        const auto qr = design.colPivHouseholderQr();
        if (qr.rank() != 2) {
            return tl::make_unexpected("samples must have distinct x values");
        }
        const Eigen::Vector2d coefficients = qr.solve(values);
        const double rmse = (design * coefficients - values).norm() / std::sqrt(static_cast<double>(count));
        return LinearFit {coefficients[0], coefficients[1], rmse};
    }

    LinearFit fit_line(std::span<const Sample> samples)
    {
        const auto result = try_fit_line(samples);
        if (!result) {
            throw std::invalid_argument(result.error());
        }
        return *result;
    }

    std::string format_fit(const LinearFit& fit)
    {
        return fmt::format("y = {:.6g} * x + {:.6g}; RMSE = {:.6g}", fit.slope, fit.intercept, fit.rmse);
    }

    std::string format_fit_xml(const LinearFit& fit)
    {
        tinyxml2::XMLPrinter xml(nullptr, true);
        xml.OpenElement("fit");
        xml.PushAttribute("slope", fit.slope);
        xml.PushAttribute("intercept", fit.intercept);
        xml.PushAttribute("rmse", fit.rmse);
        xml.CloseElement();
        return xml.CStr();
    }

} // namespace myproject
