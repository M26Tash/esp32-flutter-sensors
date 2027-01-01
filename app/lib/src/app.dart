import 'package:esp32_sensors/src/common/theme/app_theme.dart';
import 'package:esp32_sensors/src/features/sensors/page/sensors_page.dart';
import 'package:material_ui/material_ui.dart';

class App extends StatelessWidget {
  const App({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      debugShowCheckedModeBanner: false,
      theme: AppTheme.light,
      darkTheme: AppTheme.dark,
      home: const SensorsPage(),
    );
  }
}
