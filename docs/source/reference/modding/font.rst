Fonts
#####

Default UI font and font used in magic scrolls are defined in ``openmw.cfg``:

.. code-block:: openmwcfg
  :caption: openmw.cfg

  fallback=Fonts_Font_0,MysticCards
  fallback=Fonts_Font_2,DemonicLetters

When there are no ``Fonts_Font_*`` lines in user's ``openmw.cfg``, built-in TrueType fonts are used.
Font used by console and another debug windows is not configurable (so ``Fonts_Font_1`` is unused).

Morrowind .fnt fonts
--------------------

Morrowind uses a custom ``.fnt`` file format. It is not compatible with the Windows Font File ``.fnt`` format.
To our knowledge, the format is undocumented. OpenMW can load this format and convert it on the fly into something usable
(see font loader `source code <https://gitlab.com/OpenMW/openmw/blob/master/components/fontloader/fontloader.cpp>`_).
You can use --export-fonts command line option to write the converted font
(a PNG image and an XML file describing the position of each glyph in the image) to the current directory.

They can be used instead of TrueType fonts if needed by specifying their ``.fnt`` files names in the ``openmw.cfg``. For example:

.. code-block:: openmwcfg
  :caption: openmw.cfg

  fallback=Fonts_Font_0,magic_cards_regular
  fallback=Fonts_Font_2,daedric_font

In this example OpenMW will search for ``magic_cards_regular.fnt`` and ``daedric_font.fnt`` in the ``Fonts`` folder in data directories.
If they are not found, built-in TrueType fonts will be used as a fallback.
Note that an import wizard copies values from ``Morrowind.ini``, so bitmap fonts will be used after import.
If such behaviour is undesirable, ``Fonts_Font*`` entries should be removed from ``openmw.cfg``.

TrueType fonts
--------------

Unlike vanilla Morrowind, OpenMW directly supports TrueType (``.ttf``) fonts. This is the recommended fonts format.
OpenMW has build-in TrueType fonts: MysticCards, DemonicLetters and DejaVuLGCSansMono, which are used by default.
TrueType fonts are configured via ``openmw.cfg`` too:

.. code-block:: openmwcfg
  :caption: openmw.cfg

  fallback=Fonts_Font_0,MysticCards
  fallback=Fonts_Font_2,DemonicLetters

In this example, OpenMW will scan ``Fonts`` folder in data directories for ``.omwfont`` files.
These files are XML files with schema provided by MyGUI. OpenMW uses ``.omwfont`` files which name (without extension) matches ``openmw.cfg`` entries.

It is also possible to adjust the font size via ``settings.cfg`` file:

.. code-block:: ini
  :caption: settings.cfg

  [GUI]
  font size = 16

The ``font size`` setting accepts clamped values in range from 12 to 18.

Any Size property in the ``.omwfont`` file has no effect because the engine overrides it.

The engine automatically takes UI scaling factor into account, so don't account for it when tweaking the settings.

Chinese text in existing ESP files
----------------------------------

In the launcher's **Data Files** tab, select the encoding used when the ESP was saved.
You can also set it in your user ``openmw.cfg``.

==========================  ================================  ====================
Encoding of the ESP         Launcher selection                openmw.cfg setting
==========================  ================================  ====================
GBK (Windows CP936)         Simplified Chinese (GBK)          ``encoding=win936``
Big5 (Windows CP950)        Traditional Chinese (Big5)        ``encoding=win950``
UTF-8 (either script)       UTF-8                             ``encoding=utf8``
==========================  ================================  ====================

One encoding applies to all loaded legacy ESM and ESP files. If you are unsure how a file was saved,
run ``esmtool dump --encoding win950 "MyMod.esp"`` and inspect a known name or line of dialogue.
Repeat with ``win936`` or ``utf8`` until the text matches. Use a UTF-8-capable terminal for the preview.

Some translations rename dialogue topics. To let players use topics learned under their original names,
place a ``.top`` file with the same base name as the translation ESP in an enabled data directory.
Each line contains the original topic name, a tab, and the translated topic name, in the ESP's encoding.
OpenMW shows the translated topic and uses its replies when the NPC can discuss it.

Menus, dialogue, books, and scrolls also need a font with Chinese glyphs.

#. Choose a TrueType font with the characters your mod uses. An SC font uses mainland glyph shapes,
   while a TC font uses Taiwanese shapes. A UTF-8 ESP can contain both scripts.
#. In an enabled data directory, create a ``Fonts`` folder and place a copy of your font there
   as ``Chinese.ttf``. OpenMW's included ``Chinese.omwfont`` reads that filename.
#. Set the following entries in your user ``openmw.cfg``, replacing any existing values for those keys, and restart OpenMW.

   .. code-block:: openmwcfg

      fallback=Fonts_Font_0,Chinese
      fallback=Fonts_Font_2,Chinese

If the preview is correct but individual characters appear as boxes in the game, check that the font
contains those glyphs. For rare characters outside the supplied ranges, copy ``Chinese.omwfont`` into the
same ``Fonts`` folder and add their decimal Unicode code points to its ``Codes`` list.
