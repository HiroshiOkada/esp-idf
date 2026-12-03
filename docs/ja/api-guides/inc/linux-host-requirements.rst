- ESP-IDF のインストール（ESP-IDF の要件をすべて含む）
- システムパッケージ要件（``libbsd``、``libbsd-dev``）
- 十分に新しい Linux または macOS と GCC コンパイラ
- アプリケーションが依存するすべてのコンポーネントは、Linux ターゲットでサポートされる（Linux/POSIX シミュレータ）かモック可能である必要がある

Linux ターゲットで動作するアプリケーションは、アプリケーションのルートディレクトリの CMakeLists.txt で ``COMPONENTS`` 変数を ``main`` に設定する必要があります。

.. code-block:: cmake

  set(COMPONENTS main)


これにより、便宜上 ESP-IDF のすべてのコンポーネントがビルドに自動含まれることを防ぎます。
