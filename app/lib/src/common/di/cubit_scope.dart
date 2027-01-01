import 'package:esp32_sensors/src/common/di/injector.dart';
import 'package:flutter_bloc/flutter_bloc.dart';
import 'package:material_ui/material_ui.dart';

final class CubitScope<T extends Cubit<Object?>> extends StatelessWidget {
  static C of<C extends Cubit<Object?>>(BuildContext context) =>
      context.read<C>();

  final Widget child;

  const CubitScope({
    required this.child,
    super.key,
  });

  @override
  Widget build(BuildContext context) {
    return BlocProvider<T>(
      create: (_) => i.get<T>(),
      child: child,
    );
  }
}
