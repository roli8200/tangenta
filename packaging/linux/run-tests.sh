# Testlauf von build-deb.sh und build-rpm.sh (wird im Container mit «source» eingebunden).
# TANGENTA_TESTS:
#   full (Vorgabe, Box)  alle Testprogramme, jeder Fehler bricht ab
#   core                 nur tst_core, vollständig und verpflichtend (GitHub Actions)
#   all                  tst_core verpflichtend, die übrigen Testprogramme nur als Bericht (ein Fehler dort
#                        bricht nicht ab, steht aber im Protokoll: «Bericht übrige Tests: ...»)
# run_tests <qt-dir> [befehl-vor-ctest ...]: läuft in /build
run_tests() {
    local qt=$1
    shift
    local jobs=${TANGENTA_TEST_JOBS:-4} rc=0
    (
        cd /build
        export QT_QPA_PLATFORM=offscreen VEK_REQUIRE_TIFF=1 VEK_NO_TIMING=1 LD_LIBRARY_PATH="$qt/lib"
        case "${TANGENTA_TESTS:-full}" in
            full) "$@" ctest --output-on-failure -j"$jobs" ;;
            core) "$@" ctest --output-on-failure -R '^tst_core$' ;;
            all)
                "$@" ctest --output-on-failure -R '^tst_core$'
                "$@" ctest --output-on-failure -j"$jobs" -E '^tst_core$' || rc=$?
                if [ "$rc" = 0 ]; then echo "Bericht übrige Tests: in Ordnung"; else echo "Bericht übrige Tests: FEHLER (ctest Code $rc)"; fi
                ;;
            *) echo "TANGENTA_TESTS: full, core oder all erwartet"; exit 1 ;;
        esac
    )
}
