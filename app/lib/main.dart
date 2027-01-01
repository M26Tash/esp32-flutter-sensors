import 'package:esp32_sensors/src/app.dart';
import 'package:esp32_sensors/src/common/di/injector.dart';
import 'package:material_ui/material_ui.dart';

void main() {
  injectDependencies();

  runApp(
    const App(),
  );
}
