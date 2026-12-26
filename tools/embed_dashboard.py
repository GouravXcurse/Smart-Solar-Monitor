from pathlib import Path
root = Path(__file__).resolve().parents[1]
html = (root / 'dashboard/index.html').read_text(encoding='utf-8')
if ')SOLARHTML"' in html:
    raise ValueError('Raw string delimiter occurs in HTML')
(root / 'SmartSolar/dashboard.h').write_bytes(('#pragma once\n#include <Arduino.h>\nconst char DASHBOARD_HTML[] PROGMEM = R"SOLARHTML(' + html + ')SOLARHTML";\n').encode('utf-8'))
