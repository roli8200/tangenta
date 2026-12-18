#include "BuildInfo.h"

#include "tangenta-build.h" // erzeugt von CMakeLists.txt

namespace vek {

int buildNumber() { return VEK_BUILD_NUMBER; }

QString versionWithBuild(const QString& version)
{
    return buildNumber() > 0 ? QStringLiteral("%1 Build %2").arg(version).arg(buildNumber()) : version;
}

} // namespace vek
