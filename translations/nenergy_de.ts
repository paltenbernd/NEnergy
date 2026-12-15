<?xml version='1.0' encoding='utf-8'?>
<!DOCTYPE TS>
<TS version="2.1" language="de_DE" sourcelanguage="en">
<context>
    <name>ConfigField</name>
    <message>
        <source>Performance Ratio</source>
        <translation>Performance Ratio</translation>
    </message>
    <message>
        <source>Efficiency factor for solar generation. It reduces the theoretical output to account for real-world losses such as inverter losses, shading, and panel inefficiency.</source>
        <translation>Wirkungsgradfaktor der Solarerzeugung. Er verringert den theoretischen Ertrag um reale Verluste wie Wechselrichterverluste, Verschattung und Modulverluste.</translation>
    </message>
    <message>
        <source>Temperature Coefficient</source>
        <translation>Temperaturkoeffizient</translation>
    </message>
    <message>
        <source>Defines how much solar output changes when the temperature differs from the reference temperature. Higher temperatures usually reduce panel efficiency.</source>
        <translation>Legt fest, wie stark sich der Solarertrag ändert, wenn die Temperatur von der Referenztemperatur abweicht. Höhere Temperaturen verringern meist den Wirkungsgrad.</translation>
    </message>
    <message>
        <source>Reference Temperature</source>
        <translation>Referenztemperatur</translation>
    </message>
    <message>
        <source>Temperature used as the baseline for solar panel efficiency. Deviations from this value are used together with the temperature coefficient.</source>
        <translation>Bezugstemperatur für den Wirkungsgrad der Solarmodule. Abweichungen davon werden zusammen mit dem Temperaturkoeffizienten berücksichtigt.</translation>
    </message>
    <message>
        <source>Consumption / Person / Day</source>
        <translation>Verbrauch / Person / Tag</translation>
    </message>
    <message>
        <source>Base electricity consumption per person per day. This value is multiplied by the number of people in a household.</source>
        <translation>Grundverbrauch an Strom pro Person und Tag. Der Wert wird mit der Anzahl der Personen im Haushalt multipliziert.</translation>
    </message>
    <message>
        <source>EV Consumption / Day</source>
        <translation>E-Auto-Verbrauch / Tag</translation>
    </message>
    <message>
        <source>Daily electricity consumption added when a household owns an electric vehicle.</source>
        <translation>Täglicher Stromverbrauch, der hinzukommt, wenn ein Haushalt ein Elektroauto besitzt.</translation>
    </message>
    <message>
        <source>EV Cold Threshold</source>
        <translation>E-Auto-Kälteschwelle</translation>
    </message>
    <message>
        <source>Temperature below which EV consumption increases because cold weather reduces battery and charging efficiency.</source>
        <translation>Temperatur, unterhalb der der Verbrauch von E-Autos steigt, weil Kälte die Effizienz von Akku und Ladevorgang verringert.</translation>
    </message>
    <message>
        <source>EV Cold Increase / Degree</source>
        <translation>E-Auto-Mehrverbrauch / Grad</translation>
    </message>
    <message>
        <source>Percentage increase in EV consumption for every degree below the EV cold threshold.</source>
        <translation>Prozentualer Mehrverbrauch von E-Autos für jedes Grad unterhalb der Kälteschwelle.</translation>
    </message>
    <message>
        <source>Heat Pump Threshold</source>
        <translation>Wärmepumpen-Schwelle</translation>
    </message>
    <message>
        <source>Temperature below which the heat pump starts consuming additional electricity for heating.</source>
        <translation>Temperatur, unterhalb der die Wärmepumpe zusätzlichen Strom zum Heizen verbraucht.</translation>
    </message>
    <message>
        <source>Heat Pump Base / Degree</source>
        <translation>Wärmepumpe / Grad</translation>
    </message>
    <message>
        <source>Additional heat pump consumption per degree below the heat pump threshold.</source>
        <translation>Zusätzlicher Verbrauch der Wärmepumpe pro Grad unterhalb der Wärmepumpen-Schwelle.</translation>
    </message>
    <message>
        <source>Base Grid Price</source>
        <translation>Netz-Grundpreis</translation>
    </message>
    <message>
        <source>Starting price for local grid electricity before supply and demand adjustments are applied.</source>
        <translation>Ausgangspreis für Strom aus dem lokalen Netz, bevor Angebot und Nachfrage berücksichtigt werden.</translation>
    </message>
    <message>
        <source>Min Grid Price</source>
        <translation>Minimaler Netzpreis</translation>
    </message>
    <message>
        <source>Lowest possible local grid price after price adjustments. Prevents the calculated price from becoming unrealistically low.</source>
        <translation>Niedrigster möglicher Netzpreis nach Preisanpassungen. Verhindert unrealistisch niedrige Preise.</translation>
    </message>
    <message>
        <source>Max Grid Price</source>
        <translation>Maximaler Netzpreis</translation>
    </message>
    <message>
        <source>Highest possible local grid price after price adjustments. Prevents the calculated price from becoming unrealistically high.</source>
        <translation>Höchster möglicher Netzpreis nach Preisanpassungen. Verhindert unrealistisch hohe Preise.</translation>
    </message>
    <message>
        <source>Price Sensitivity</source>
        <translation>Preissensitivität</translation>
    </message>
    <message>
        <source>Controls how strongly the local grid price reacts to surplus or shortage in the neighborhood grid.</source>
        <translation>Bestimmt, wie stark der lokale Netzpreis auf Überschuss oder Mangel im Nachbarschaftsnetz reagiert.</translation>
    </message>
    <message>
        <source>Grid Fee</source>
        <translation>Netzentgelt</translation>
    </message>
    <message>
        <source>Additional fee added to the local grid price for buyers. This represents grid usage or transaction costs.</source>
        <translation>Aufschlag auf den Netzpreis für Käufer. Er steht für Netznutzungs- oder Transaktionskosten.</translation>
    </message>
    <message>
        <source>Default Provider Price</source>
        <translation>Standard-Anbieterpreis</translation>
    </message>
    <message>
        <source>Electricity price of a regular provider. It applies to every house without an individual provider price (House Settings) and is used to compare local grid prices and calculate savings.</source>
        <translation>Strompreis eines regulären Anbieters. Er gilt für jedes Haus ohne eigenen Anbieterpreis (Häuser) und dient zum Vergleich mit dem Netzpreis und zur Berechnung der Ersparnis.</translation>
    </message>
    <message>
        <source>Feed-in Tariff (EEG)</source>
        <translation>EEG-Einspeisevergütung</translation>
    </message>
    <message>
        <source>Statutory feed-in tariff (EEG) for surplus solar energy that is not sold in the neighbourhood and is fed into the public grid. It applies to every house without an individual feed-in tariff (House Settings). Default: 7.70 ct/kWh for partial feed-in of systems up to 10 kWp commissioned from 1 August 2026. 0 means the surplus is not paid, as in the original application.</source>
        <translation>Gesetzliche Einspeisevergütung (EEG) für überschüssigen Solarstrom, den die Nachbarschaft nicht abnimmt und der ins öffentliche Netz eingespeist wird. Sie gilt für jedes Haus ohne eigene Einspeisevergütung (Häuser). Standard: 7,70 ct/kWh bei Teileinspeisung für Anlagen bis 10 kWp mit Inbetriebnahme ab 1. August 2026. 0 bedeutet, dass der Überschuss nicht vergütet wird, wie in der Originalanwendung.</translation>
    </message>
    <message>
        <source>Default Peak Power</source>
        <translation>Standard-Peak-Leistung</translation>
    </message>
    <message>
        <source>Maximum solar panel capacity under ideal conditions. It applies to every house without an individual peak power (House Settings). Higher values increase the possible daily solar generation.</source>
        <translation>Maximale Leistung der Solaranlage unter idealen Bedingungen. Sie gilt für jedes Haus ohne eigene Peak-Leistung (Häuser). Höhere Werte erhöhen die mögliche tägliche Solarerzeugung.</translation>
    </message>
</context>
<context>
    <name>NEnergy::AboutPage</name>
    <message>
        <source>License</source>
        <translation>Lizenz</translation>
    </message>
    <message>
        <source>Back</source>
        <translation>Zurück</translation>
    </message>
    <message>
        <source>Neighbourhood Energy</source>
        <translation>Neighbourhood Energy</translation>
    </message>
    <message>
        <source>Version %1</source>
        <translation>Version %1</translation>
    </message>
    <message>
        <source>Simulation of a neighborhood energy grid in which houses with solar panels sell their surplus to their neighbors.</source>
        <translation>Simulation eines Nachbarschafts-Stromnetzes, in dem Häuser mit Solaranlage ihren Überschuss an die Nachbarn verkaufen.</translation>
    </message>
    <message>
        <source>Author: %1 &amp;lt;&lt;a href="mailto:%2"&gt;%2&lt;/a&gt;&amp;gt;</source>
        <translation>Autor: %1 &amp;lt;&lt;a href="mailto:%2"&gt;%2&lt;/a&gt;&amp;gt;</translation>
    </message>
    <message>
        <source>This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version (%1).</source>
        <translation>Dieses Programm ist freie Software: Sie können es unter den Bedingungen der GNU General Public License, wie von der Free Software Foundation veröffentlicht, weitergeben und/oder verändern, entweder gemäß Version 3 der Lizenz oder (nach Ihrer Wahl) jeder späteren Version (%1).</translation>
    </message>
</context>
<context>
    <name>NEnergy::HeaderPanel</name>
    <message>
        <source>NEIGHBORHOOD ENERGY GRID SIMULATION</source>
        <translation>SIMULATION EINES NACHBARSCHAFTS-STROMNETZES</translation>
    </message>
    <message>
        <source>Monitoring and simulation dashboard</source>
        <translation>Übersicht und Simulation</translation>
    </message>
    <message>
        <source>Animations</source>
        <translation>Animationen</translation>
    </message>
    <message>
        <source>Season</source>
        <translation>Jahreszeit</translation>
    </message>
    <message>
        <source>Energy</source>
        <translation>Energie</translation>
    </message>
    <message>
        <source>Opt all in</source>
        <translation>Alle anmelden</translation>
    </message>
    <message>
        <source>Opt all out</source>
        <translation>Alle abmelden</translation>
    </message>
    <message>
        <source>Temperature</source>
        <translation>Temperatur</translation>
    </message>
    <message>
        <source>avg</source>
        <translation>Ø</translation>
    </message>
    <message>
        <source>Solar irradiation</source>
        <translation>Sonneneinstrahlung</translation>
    </message>
    <message>
        <source>Add all houses to the neighborhood grid</source>
        <translation>Alle Häuser zum Nachbarschaftsnetz hinzufügen</translation>
    </message>
    <message>
        <source>Remove all houses from the neighborhood grid</source>
        <translation>Alle Häuser aus dem Nachbarschaftsnetz entfernen</translation>
    </message>
    <message>
        <source>About the simulation</source>
        <translation>Über die Simulation</translation>
    </message>
    <message>
        <source>Advanced Settings</source>
        <translation>Erweiterte Einstellungen</translation>
    </message>
    <message>
        <source>Seasonal background animations</source>
        <translation>Jahreszeitliche Hintergrundanimationen</translation>
    </message>
    <message>
        <source>Animated energy flow in the grid</source>
        <translation>Animierter Energiefluss im Netz</translation>
    </message>
</context>
<context>
    <name>NEnergy::HouseTableModel</name>
    <message>
        <source>House</source>
        <translation>Haus</translation>
    </message>
    <message>
        <source>Solar</source>
        <translation>Solar</translation>
    </message>
    <message>
        <source>Heat Pump</source>
        <translation>Wärmepumpe</translation>
    </message>
    <message>
        <source>EVs</source>
        <translation>E-Autos</translation>
    </message>
    <message>
        <source>People</source>
        <translation>Personen</translation>
    </message>
    <message>
        <source>%1 (default)</source>
        <translation>%1 (Standard)</translation>
    </message>
    <message>
        <source>Price this household pays its external provider in €/kWh. Leave the field empty to use the default provider price of the calculation settings.</source>
        <translation>Preis, den dieser Haushalt seinem externen Anbieter zahlt, in €/kWh. Leer lassen, um den Standard-Anbieterpreis aus den Berechnungseinstellungen zu verwenden.</translation>
    </message>
    <message>
        <source>Provider Price (€/kWh)</source>
        <translation>Anbieterpreis (€/kWh)</translation>
    </message>
    <message>
        <source>EEG feed-in tariff of this solar system in €/kWh, paid for surplus energy that the neighbourhood does not buy. Energy sold to the neighbourhood always earns the global grid seller price. Leave the field empty to use the default feed-in tariff of the calculation settings.</source>
        <translation>EEG-Einspeisevergütung dieser Solaranlage in €/kWh, gezahlt für überschüssigen Strom, den die Nachbarschaft nicht abnimmt. Für Strom, der an die Nachbarschaft verkauft wird, gilt immer der globale Verkäuferpreis des Netzes. Leer lassen, um die Einspeisevergütung aus den Berechnungseinstellungen zu verwenden.</translation>
    </message>
    <message>
        <source>Only houses with solar panels feed energy into the grid.</source>
        <translation>Nur Häuser mit Solaranlage speisen Strom ein.</translation>
    </message>
    <message>
        <source>Feed-in Tariff (€/kWh)</source>
        <translation>Einspeisevergütung (€/kWh)</translation>
    </message>
    <message>
        <source>Peak power of the solar system in kWp. Leave the field empty to use the default peak power of the calculation settings. The generation is proportional to the peak power.</source>
        <translation>Peak-Leistung der Solaranlage in kWp. Leer lassen, um die Standard-Peak-Leistung aus den Berechnungseinstellungen zu verwenden. Die Erzeugung ist proportional zur Peak-Leistung.</translation>
    </message>
    <message>
        <source>Only houses with solar panels have a solar system.</source>
        <translation>Nur Häuser mit Solaranlage haben diese Angaben.</translation>
    </message>
    <message>
        <source>Roof tilt of the solar panels in degrees (0° = flat, 90° = vertical). Together with the orientation it determines the yield factor.</source>
        <translation>Dachneigung der Solarmodule in Grad (0° = flach, 90° = senkrecht). Zusammen mit der Ausrichtung bestimmt sie den Ertragsfaktor.</translation>
    </message>
    <message>
        <source>Compass direction the roof faces. Together with the roof tilt it determines the yield factor.</source>
        <translation>Himmelsrichtung, in die das Dach zeigt. Zusammen mit der Dachneigung bestimmt sie den Ertragsfaktor.</translation>
    </message>
    <message>
        <source>Peak Power (kWp)</source>
        <translation>Peak-Leistung (kWp)</translation>
    </message>
    <message>
        <source>Roof Tilt</source>
        <translation>Dachneigung</translation>
    </message>
    <message>
        <source>Orientation</source>
        <translation>Ausrichtung</translation>
    </message>
    <message>
        <source>Yield Factor</source>
        <translation>Ertragsfaktor</translation>
    </message>
    <message>
        <source>Yield of the solar system relative to the optimum (south, 30–40° tilt = 100 %). The daily generation is multiplied by this percentage.</source>
        <translation>Ertrag der Solaranlage im Verhältnis zum Optimum (Süd, 30–40° Neigung = 100 %). Die tägliche Erzeugung wird mit diesem Prozentsatz multipliziert.</translation>
    </message>
</context>
<context>
    <name>NEnergy::InfoSidebar</name>
    <message>
        <source>YEARLY AVERAGE</source>
        <translation>JAHRESDURCHSCHNITT</translation>
    </message>
    <message>
        <source>Grid</source>
        <translation>Netz</translation>
    </message>
    <message>
        <source>Gains</source>
        <translation>Gewinne</translation>
    </message>
    <message>
        <source>€/yr</source>
        <translation>€/Jahr</translation>
    </message>
    <message>
        <source>Savings</source>
        <translation>Ersparnis</translation>
    </message>
    <message>
        <source>Opted out</source>
        <translation>Abgemeldet</translation>
    </message>
    <message>
        <source>Opted in</source>
        <translation>Angemeldet</translation>
    </message>
    <message>
        <source>House with solar panel</source>
        <translation>Haus mit Solaranlage</translation>
    </message>
    <message>
        <source>Power line</source>
        <translation>Stromleitung</translation>
    </message>
    <message>
        <source>Not participating in grid</source>
        <translation>Nimmt nicht am Netz teil</translation>
    </message>
    <message>
        <source>Participating in grid</source>
        <translation>Nimmt am Netz teil</translation>
    </message>
    <message>
        <source>Generation visible on hover</source>
        <translation>Erzeugung beim Überfahren sichtbar</translation>
    </message>
    <message>
        <source>Neighborhood energy grid</source>
        <translation>Nachbarschafts-Stromnetz</translation>
    </message>
    <message>
        <source>The grid represents all connected houses sharing power in the neighborhood energy network.</source>
        <translation>Das Netz umfasst alle angeschlossenen Häuser, die sich im Nachbarschafts-Stromnetz Energie teilen.</translation>
    </message>
    <message>
        <source>Average yearly gains of a house with solar panels in the grid</source>
        <translation>Durchschnittlicher Jahresgewinn eines Hauses mit Solaranlage im Netz</translation>
    </message>
    <message>
        <source>Average yearly savings of a house without solar panels in the grid</source>
        <translation>Durchschnittliche Jahresersparnis eines Hauses ohne Solaranlage im Netz</translation>
    </message>
    <message>
        <source>LEGEND</source>
        <translation>LEGENDE</translation>
    </message>
</context>
<context>
    <name>NEnergy::IntroPage</name>
    <message>
        <source>Neighborhood Energy Grid Simulation</source>
        <translation>Simulation eines Nachbarschafts-Stromnetzes</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
    <message>
        <source>This simulation models a neighborhood energy grid over the course of an entire year. Each selected day represents one simulated day with changing weather conditions, solar energy generation, household consumption, and dynamic energy prices.</source>
        <translation>Diese Simulation bildet ein Nachbarschafts-Stromnetz über ein ganzes Jahr ab. Jeder gewählte Tag steht für einen simulierten Tag mit wechselndem Wetter, Solarerzeugung, Haushaltsverbrauch und dynamischen Strompreisen.</translation>
    </message>
    <message>
        <source>Houses with solar panels can generate and sell surplus energy, while houses without solar panels can buy energy from the shared neighborhood grid instead of relying only on external providers.</source>
        <translation>Häuser mit Solaranlage erzeugen Strom und verkaufen ihren Überschuss, Häuser ohne Solaranlage können Strom aus dem gemeinsamen Nachbarschaftsnetz beziehen, statt nur auf externe Anbieter angewiesen zu sein.</translation>
    </message>
    <message>
        <source>Click on houses to &lt;b&gt;add&lt;/b&gt; them to or &lt;b&gt;remove&lt;/b&gt; them from the grid. The play button starts and pauses the simulation.</source>
        <translation>Klicken Sie auf Häuser, um sie zum Netz &lt;b&gt;hinzuzufügen&lt;/b&gt; oder daraus zu &lt;b&gt;entfernen&lt;/b&gt;. Der Play-Button startet und pausiert die Simulation.</translation>
    </message>
    <message>
        <source>Settings are loaded from and saved to settings files (JSON) with &lt;b&gt;File → Load Settings&lt;/b&gt; and &lt;b&gt;File → Save Settings&lt;/b&gt;.</source>
        <translation>Einstellungen werden mit &lt;b&gt;Datei → Einstellungen laden&lt;/b&gt; und &lt;b&gt;Datei → Einstellungen speichern&lt;/b&gt; aus Einstellungsdateien (JSON) geladen bzw. darin gespeichert.</translation>
    </message>
</context>
<context>
    <name>NEnergy::MainWindow</name>
    <message>
        <source>NEnergy – Neighbourhood Energy</source>
        <translation>NEnergy – Neighbourhood Energy</translation>
    </message>
    <message>
        <source>Zoom (Ctrl + mouse wheel, Ctrl++, Ctrl+-, Ctrl+0)</source>
        <translation>Zoom (Strg + Mausrad, Strg++, Strg+-, Strg+0)</translation>
    </message>
    <message>
        <source>NEnergy is already running.</source>
        <translation>NEnergy läuft bereits.</translation>
    </message>
    <message>
        <source>&amp;Pause</source>
        <translation>&amp;Pause</translation>
    </message>
    <message>
        <source>&amp;Play</source>
        <translation>&amp;Abspielen</translation>
    </message>
    <message>
        <source>House %1 joined the neighborhood grid.</source>
        <translation>Haus %1 ist dem Nachbarschaftsnetz beigetreten.</translation>
    </message>
    <message>
        <source>House %1 left the neighborhood grid.</source>
        <translation>Haus %1 hat das Nachbarschaftsnetz verlassen.</translation>
    </message>
    <message>
        <source>All houses joined the neighborhood grid.</source>
        <translation>Alle Häuser sind dem Nachbarschaftsnetz beigetreten.</translation>
    </message>
    <message>
        <source>All houses left the neighborhood grid.</source>
        <translation>Alle Häuser haben das Nachbarschaftsnetz verlassen.</translation>
    </message>
    <message>
        <source>Zoom: %1 %</source>
        <translation>Zoom: %1 %</translation>
    </message>
    <message>
        <source>Database error: %1</source>
        <translation>Datenbankfehler: %1</translation>
    </message>
    <message>
        <source>&amp;Quit</source>
        <translation>&amp;Beenden</translation>
    </message>
    <message>
        <source>Zoom &amp;In</source>
        <translation>Ver&amp;größern</translation>
    </message>
    <message>
        <source>Zoom &amp;Out</source>
        <translation>Ver&amp;kleinern</translation>
    </message>
    <message>
        <source>&amp;Actual Size</source>
        <translation>&amp;Originalgröße</translation>
    </message>
    <message>
        <source>&amp;Season Animations</source>
        <translation>&amp;Jahreszeit-Animationen</translation>
    </message>
    <message>
        <source>&amp;Energy Animations</source>
        <translation>&amp;Energie-Animationen</translation>
    </message>
    <message>
        <source>&amp;Full Screen Mode</source>
        <translation>&amp;Vollbildmodus</translation>
    </message>
    <message>
        <source>P&amp;revious Day</source>
        <translation>&amp;Vorheriger Tag</translation>
    </message>
    <message>
        <source>&amp;Next Day</source>
        <translation>&amp;Nächster Tag</translation>
    </message>
    <message>
        <source>Opt All &amp;In</source>
        <translation>Alle &amp;anmelden</translation>
    </message>
    <message>
        <source>Opt All &amp;Out</source>
        <translation>Alle a&amp;bmelden</translation>
    </message>
    <message>
        <source>&amp;Configure NEnergy…</source>
        <translation>NEnergy &amp;einrichten …</translation>
    </message>
    <message>
        <source>Configure &amp;Notifications…</source>
        <translation>&amp;Benachrichtigungen einrichten …</translation>
    </message>
    <message>
        <source>&amp;Introduction</source>
        <translation>&amp;Einführung</translation>
    </message>
    <message>
        <source>&amp;About NEnergy</source>
        <translation>&amp;Über NEnergy</translation>
    </message>
    <message>
        <source>&amp;File</source>
        <translation>&amp;Datei</translation>
    </message>
    <message>
        <source>&amp;View</source>
        <translation>&amp;Ansicht</translation>
    </message>
    <message>
        <source>&amp;Simulation</source>
        <translation>&amp;Simulation</translation>
    </message>
    <message>
        <source>Se&amp;ttings</source>
        <translation>&amp;Einstellungen</translation>
    </message>
    <message>
        <source>&amp;Help</source>
        <translation>&amp;Hilfe</translation>
    </message>
    <message>
        <source>The settings have been changed. Do you want to save them before leaving NEnergy?</source>
        <translation>Die Einstellungen wurden geändert. Möchten Sie sie vor dem Beenden von NEnergy speichern?</translation>
    </message>
    <message>
        <source>Do you want to save the settings before leaving NEnergy?</source>
        <translation>Möchten Sie die Einstellungen vor dem Beenden von NEnergy speichern?</translation>
    </message>
    <message>
        <source>Settings applied.</source>
        <translation>Einstellungen übernommen.</translation>
    </message>
    <message>
        <source>Default values loaded. Click “Apply” to use them.</source>
        <translation>Standardwerte geladen. Klicken Sie auf „Übernehmen“, um sie zu verwenden.</translation>
    </message>
    <message>
        <source>Load Settings</source>
        <translation>Einstellungen laden</translation>
    </message>
    <message>
        <source>No settings file loaded: the default settings are used.</source>
        <translation>Keine Einstellungsdatei geladen: Es gelten die Standard-Einstellungen.</translation>
    </message>
    <message>
        <source>The settings have been changed. Do you want to save them before loading other settings?</source>
        <translation>Die Einstellungen wurden geändert. Möchten Sie sie speichern, bevor andere Einstellungen geladen werden?</translation>
    </message>
    <message>
        <source>Save Settings</source>
        <translation>Einstellungen speichern</translation>
    </message>
    <message>
        <source>&amp;Load Settings…</source>
        <translation>Einstellungen &amp;laden …</translation>
    </message>
    <message>
        <source>&amp;Save Settings…</source>
        <translation>Einstellungen &amp;speichern …</translation>
    </message>
    <message>
        <source>The house settings could not be applied: %1</source>
        <translation>Die Haus-Einstellungen konnten nicht übernommen werden: %1</translation>
    </message>
    <message>
        <source>The calculation parameters and house settings have been applied.</source>
        <translation>Die Berechnungsparameter und Haus-Einstellungen wurden übernommen.</translation>
    </message>
    <message>
        <source>The file does not exist or cannot be read.</source>
        <translation>Die Datei existiert nicht oder kann nicht gelesen werden.</translation>
    </message>
    <message>
        <source>The settings could not be loaded from “%1”.

%2</source>
        <translation>Die Einstellungen konnten nicht aus „%1“ geladen werden.

%2</translation>
    </message>
    <message>
        <source>Settings loaded from “%1”.</source>
        <translation>Einstellungen aus „%1“ geladen.</translation>
    </message>
    <message>
        <source>The settings could not be saved to “%1”.</source>
        <translation>Die Einstellungen konnten nicht in „%1“ gespeichert werden.</translation>
    </message>
    <message>
        <source>Settings saved to “%1”.</source>
        <translation>Einstellungen in „%1“ gespeichert.</translation>
    </message>
    <message>
        <source>Save…</source>
        <translation>Speichern …</translation>
    </message>
    <message>
        <source>Don't Save</source>
        <translation>Nicht speichern</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>NEnergy-settings</source>
        <translation>NEnergy-Einstellungen</translation>
    </message>
    <message>
        <source>NEnergy settings (*.json);;All files (*)</source>
        <translation>NEnergy-Einstellungen (*.json);;Alle Dateien (*)</translation>
    </message>
    <message>
        <source>Default settings</source>
        <translation>Standard-Einstellungen</translation>
    </message>
    <message>
        <source>%1[*] – Neighbourhood Energy</source>
        <translation>%1[*] – Neighbourhood Energy</translation>
    </message>
    <message>
        <source>Settings saved as “%1”.</source>
        <translation>Einstellungen als „%1“ gespeichert.</translation>
    </message>
    <message>
        <source>Load File…</source>
        <translation>Datei laden …</translation>
    </message>
    <message>
        <source>Do you want to load a settings file? Without a file the default settings are used.</source>
        <translation>Möchten Sie eine Einstellungsdatei laden? Ohne Datei gelten die Standard-Einstellungen.</translation>
    </message>
    <message>
        <source>Use Default Settings</source>
        <translation>Standard-Einstellungen</translation>
    </message>
    <message>
        <source>The settings have been changed and not saved. Load other settings anyway?</source>
        <translation>Die Einstellungen wurden geändert und nicht gespeichert. Trotzdem andere Einstellungen laden?</translation>
    </message>
</context>
<context>
    <name>NEnergy::NeighborhoodMap</name>
    <message>
        <source>Neighborhood map</source>
        <translation>Nachbarschaftskarte</translation>
    </message>
    <message>
        <source>Click on houses to add them to or remove them from the grid.</source>
        <translation>Klicken Sie auf Häuser, um sie zum Netz hinzuzufügen oder daraus zu entfernen.</translation>
    </message>
    <message>
        <source>Power Generation</source>
        <translation>Erzeugung</translation>
    </message>
    <message>
        <source>Power Consumption</source>
        <translation>Verbrauch</translation>
    </message>
    <message>
        <source>Gains</source>
        <translation>Gewinne</translation>
    </message>
    <message>
        <source>Savings</source>
        <translation>Ersparnis</translation>
    </message>
    <message>
        <source>CURRENT</source>
        <translation>AKTUELL</translation>
    </message>
    <message>
        <source>TOTAL</source>
        <translation>GESAMT</translation>
    </message>
    <message>
        <source>House %1</source>
        <translation>Haus %1</translation>
    </message>
    <message>
        <source>in grid</source>
        <translation>im Netz</translation>
    </message>
    <message>
        <source>not in grid</source>
        <translation>nicht im Netz</translation>
    </message>
    <message>
        <source>Click to remove from grid</source>
        <translation>Klicken zum Abmelden</translation>
    </message>
    <message>
        <source>Click to add to grid</source>
        <translation>Klicken zum Anmelden</translation>
    </message>
    <message>
        <source>Provider price: %1 €/kWh</source>
        <translation>Anbieterpreis: %1 €/kWh</translation>
    </message>
    <message>
        <source>(default)</source>
        <translation>(Standard)</translation>
    </message>
    <message>
        <source>Feed-in tariff: %1 €/kWh</source>
        <translation>Einspeisevergütung: %1 €/kWh</translation>
    </message>
    <message>
        <source>Solar system: %1 kWp · %2° · %3 · yield factor %4 %</source>
        <translation>Solaranlage: %1 kWp · %2° · %3 · Ertragsfaktor %4 %</translation>
    </message>
</context>
<context>
    <name>NEnergy::NotificationCenter</name>
    <message>
        <source>Grid price above threshold</source>
        <translation>Netzpreis über dem Schwellwert</translation>
    </message>
    <message>
        <source>On %1 the buyer price rose to %2 €/kWh (threshold: %3 €/kWh).</source>
        <translation>Am %1 ist der Käuferpreis auf %2 €/kWh gestiegen (Schwellwert: %3 €/kWh).</translation>
    </message>
    <message>
        <source>Grid price below threshold</source>
        <translation>Netzpreis unter dem Schwellwert</translation>
    </message>
    <message>
        <source>On %1 the buyer price fell to %2 €/kWh (threshold: %3 €/kWh).</source>
        <translation>Am %1 ist der Käuferpreis auf %2 €/kWh gefallen (Schwellwert: %3 €/kWh).</translation>
    </message>
    <message>
        <source>Neighbourhood has a surplus</source>
        <translation>Überschuss in der Nachbarschaft</translation>
    </message>
    <message>
        <source>On %1 the neighbourhood generates more than it consumes (net flow %2 kWh).</source>
        <translation>Am %1 erzeugt die Nachbarschaft mehr, als sie verbraucht (Netto-Fluss %2 kWh).</translation>
    </message>
    <message>
        <source>Neighbourhood has a deficit</source>
        <translation>Defizit in der Nachbarschaft</translation>
    </message>
    <message>
        <source>On %1 the neighbourhood consumes more than it generates (net flow %2 kWh).</source>
        <translation>Am %1 verbraucht die Nachbarschaft mehr, als sie erzeugt (Netto-Fluss %2 kWh).</translation>
    </message>
    <message>
        <source>Simulation finished</source>
        <translation>Simulation abgeschlossen</translation>
    </message>
    <message>
        <source>Settings changed</source>
        <translation>Einstellungen geändert</translation>
    </message>
    <message>
        <source>Test notification</source>
        <translation>Testbenachrichtigung</translation>
    </message>
    <message>
        <source>Notifications from NEnergy are working.</source>
        <translation>Benachrichtigungen von NEnergy funktionieren.</translation>
    </message>
    <message>
        <source>The simulated year %1 is complete. Average buyer price in the grid: %2 €/kWh.</source>
        <translation>Das simulierte Jahr %1 ist abgeschlossen. Durchschnittlicher Käuferpreis im Netz: %2 €/kWh.</translation>
    </message>
    <message>
        <source>The simulated year %1 is complete.</source>
        <translation>Das simulierte Jahr %1 ist abgeschlossen.</translation>
    </message>
</context>
<context>
    <name>NEnergy::PricePanel</name>
    <message>
        <source>Buyer</source>
        <translation>Käufer</translation>
    </message>
    <message>
        <source>Seller</source>
        <translation>Verkäufer</translation>
    </message>
    <message>
        <source>CURRENT PRICE</source>
        <translation>AKTUELLER PREIS</translation>
    </message>
    <message>
        <source>Grid</source>
        <translation>Netz</translation>
    </message>
    <message>
        <source>AVERAGE PRICE</source>
        <translation>DURCHSCHNITTSPREIS</translation>
    </message>
    <message>
        <source>Provider</source>
        <translation>Anbieter</translation>
    </message>
    <message>
        <source>Prices for houses without solar panels that buy energy from the grid</source>
        <translation>Preise für Häuser ohne Solaranlage, die Strom aus dem Netz kaufen</translation>
    </message>
    <message>
        <source>Prices for houses with solar panels that sell their surplus</source>
        <translation>Preise für Häuser mit Solaranlage, die ihren Überschuss verkaufen</translation>
    </message>
    <message>
        <source>The grid represents all connected houses sharing power in the neighborhood energy network.</source>
        <translation>Das Netz umfasst alle angeschlossenen Häuser, die sich im Nachbarschafts-Stromnetz Energie teilen.</translation>
    </message>
    <message>
        <source>The price buyers have to pay when not participating in the neighborhood energy network</source>
        <translation>Der Preis, den Käufer zahlen, wenn sie nicht am Nachbarschafts-Stromnetz teilnehmen</translation>
    </message>
    <message>
        <source>average</source>
        <translation>Durchschnitt</translation>
    </message>
    <message>
        <source>provider</source>
        <translation>Anbieterpreis</translation>
    </message>
    <message>
        <source>%1 % above %2</source>
        <translation>%1 % über %2</translation>
    </message>
    <message>
        <source>%1 % below %2</source>
        <translation>%1 % unter %2</translation>
    </message>
    <message>
        <source>Prices are calculated as soon as houses take part in the grid.</source>
        <translation>Preise werden berechnet, sobald Häuser am Netz teilnehmen.</translation>
    </message>
    <message>
        <source>Prices need at least one house with and one house without solar panels in the grid.</source>
        <translation>Für Preise braucht das Netz mindestens ein Haus mit und eines ohne Solaranlage.</translation>
    </message>
</context>
<context>
    <name>NEnergy::SettingsPage</name>
    <message>
        <source>Energy Generation</source>
        <translation>Energieerzeugung</translation>
    </message>
    <message>
        <source>Energy Consumption</source>
        <translation>Energieverbrauch</translation>
    </message>
    <message>
        <source>Advanced Settings</source>
        <translation>Erweiterte Einstellungen</translation>
    </message>
    <message>
        <source>NEnergy can inform you with desktop notifications about events of the simulation.</source>
        <translation>NEnergy kann Sie mit Desktop-Benachrichtigungen über Ereignisse der Simulation informieren.</translation>
    </message>
    <message>
        <source>Show desktop notifications</source>
        <translation>Desktop-Benachrichtigungen anzeigen</translation>
    </message>
    <message>
        <source>When the simulated year is finished</source>
        <translation>Wenn das simulierte Jahr abgeschlossen ist</translation>
    </message>
    <message>
        <source>When the buyer grid price crosses a threshold</source>
        <translation>Wenn der Käufer-Netzpreis einen Schwellwert über- oder unterschreitet</translation>
    </message>
    <message>
        <source>When the neighborhood switches between surplus and deficit</source>
        <translation>Wenn die Nachbarschaft zwischen Überschuss und Defizit wechselt</translation>
    </message>
    <message>
        <source>When settings are saved or reset</source>
        <translation>Wenn Einstellungen gespeichert oder zurückgesetzt werden</translation>
    </message>
    <message>
        <source>Send test notification</source>
        <translation>Testbenachrichtigung senden</translation>
    </message>
    <message>
        <source>Reset to defaults</source>
        <translation>Auf Standardwerte zurücksetzen</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Calculation Settings</source>
        <translation>Berechnung</translation>
    </message>
    <message>
        <source>House Settings</source>
        <translation>Häuser</translation>
    </message>
    <message>
        <source>A notification is sent when the buyer price rises above or falls below this value.</source>
        <translation>Eine Benachrichtigung wird gesendet, wenn der Käuferpreis diesen Wert über- oder unterschreitet.</translation>
    </message>
    <message>
        <source>Price threshold:</source>
        <translation>Preisschwelle:</translation>
    </message>
    <message>
        <source>Notifications</source>
        <translation>Benachrichtigungen</translation>
    </message>
    <message>
        <source>Restore the default calculation parameters and house equipment</source>
        <translation>Standardwerte der Rechenparameter und der Hausausstattung wiederherstellen</translation>
    </message>
    <message>
        <source>Notifications are shown by the desktop. Their appearance can be configured in the notification settings of your desktop environment.</source>
        <translation>Benachrichtigungen werden von der Arbeitsfläche angezeigt. Ihr Aussehen lässt sich in den Benachrichtigungseinstellungen Ihrer Desktop-Umgebung anpassen.</translation>
    </message>
    <message>
        <source>No desktop notification service was found. Messages are shown in the status bar of the window instead.</source>
        <translation>Es wurde kein Benachrichtigungsdienst gefunden. Meldungen erscheinen stattdessen in der Statusleiste des Fensters.</translation>
    </message>
    <message>
        <source>Default: %1</source>
        <translation>Standardwert: %1</translation>
    </message>
    <message>
        <source>Range: %1 to %2</source>
        <translation>Bereich: %1 bis %2</translation>
    </message>
    <message>
        <source>Daily solar generation of every house with solar panels. The solar irradiation and the temperature come from the weather data of the simulated day.</source>
        <translation>Tägliche Solarerzeugung jedes Hauses mit Solaranlage. Sonneneinstrahlung und Temperatur stammen aus den Wetterdaten des simulierten Tages.</translation>
    </message>
    <message>
        <source>Daily electricity consumption of every house, depending on its inhabitants, electric vehicles and heat pump as well as on the temperature of the day.</source>
        <translation>Täglicher Stromverbrauch jedes Hauses, abhängig von Bewohnern, Elektroautos und Wärmepumpe sowie von der Tagestemperatur.</translation>
    </message>
    <message>
        <source>Consumption = persons × consumption per person + EVs × EV consumption × (1 + max(0, EV cold threshold − temperature) × EV cold increase) + max(0, heat pump threshold − temperature) × heat pump base per degree (only with a heat pump)</source>
        <translation>Verbrauch = Personen × Verbrauch pro Person + E-Autos × E-Auto-Verbrauch × (1 + max(0, E-Auto-Kälteschwelle − Temperatur) × E-Auto-Mehrverbrauch) + max(0, Wärmepumpen-Schwelle − Temperatur) × Wärmepumpe pro Grad (nur mit Wärmepumpe)</translation>
    </message>
    <message>
        <source>Parameters of the energy and price calculation. Hover over a group or a field for an explanation.</source>
        <translation>Parameter der Energie- und Preisberechnung. Fahren Sie mit der Maus über einen Bereich oder ein Feld, um eine Erklärung zu sehen.</translation>
    </message>
    <message>
        <source>Equipment and individual prices of the houses.</source>
        <translation>Ausstattung und individuelle Preise der Häuser.</translation>
    </message>
    <message>
        <source>Which desktop notifications NEnergy sends.</source>
        <translation>Welche Desktop-Benachrichtigungen NEnergy sendet.</translation>
    </message>
    <message>
        <source>Discard the changes and return to the simulation (Escape)</source>
        <translation>Änderungen verwerfen und zur Simulation zurückkehren (Esc)</translation>
    </message>
    <message>
        <source>Dynamic price of the neighbourhood grid, the same for all houses. A surplus lowers the price, a shortage raises it. Surplus solar energy that the neighbourhood does not buy is fed into the public grid and paid with the EEG feed-in tariff. Savings are compared with the provider price.</source>
        <translation>Dynamischer Preis des Nachbarschaftsnetzes, für alle Häuser gleich. Ein Überschuss senkt den Preis, ein Mangel erhöht ihn. Solarstrom, den die Nachbarschaft nicht abnimmt, wird ins öffentliche Netz eingespeist und mit der EEG-Einspeisevergütung bezahlt. Die Ersparnis wird mit dem Anbieterpreis verglichen.</translation>
    </message>
    <message>
        <source>Seller price = base grid price × (1 − price sensitivity × net flow / consumption), limited to min and max grid price&lt;br/&gt;Buyer price = seller price + grid fee&lt;br/&gt;Gains = energy sold in the neighbourhood × seller price + energy fed into the public grid × feed-in tariff</source>
        <translation>Verkäuferpreis = Netz-Grundpreis × (1 − Preissensitivität × Netto-Fluss / Verbrauch), begrenzt auf minimalen und maximalen Netzpreis&lt;br/&gt;Käuferpreis = Verkäuferpreis + Netzentgelt&lt;br/&gt;Gewinn = an die Nachbarschaft verkaufter Strom × Verkäuferpreis + ins öffentliche Netz eingespeister Strom × Einspeisevergütung</translation>
    </message>
    <message>
        <source>Neighbourhood Price</source>
        <translation>Nachbarschaftspreis</translation>
    </message>
    <message>
        <source>Generation = irradiation / 100 × 3 × peak power of the house × performance ratio × temperature factor × yield factor&lt;br/&gt;Temperature factor = 1 − max(0, temperature − reference temperature) × temperature coefficient, but at least 0.85&lt;br/&gt;Yield factor = percentage for roof tilt and orientation of the house (south, 30° = 100 %)</source>
        <translation>Erzeugung = Einstrahlung / 100 × 3 × Peak-Leistung des Hauses × Performance Ratio × Temperaturfaktor × Ertragsfaktor&lt;br/&gt;Temperaturfaktor = 1 − max(0, Temperatur − Referenztemperatur) × Temperaturkoeffizient, mindestens jedoch 0,85&lt;br/&gt;Ertragsfaktor = Prozentsatz für Dachneigung und Ausrichtung des Hauses (Süd, 30° = 100 %)</translation>
    </message>
    <message>
        <source>Equipment, solar system and prices of the houses. Leave peak power or a price empty to use the default of the calculation settings. Roof tilt and orientation determine the yield factor that scales the generation. Energy sold to the neighbourhood is always paid with the global neighbourhood price. Whether a house takes part in the grid is chosen by clicking it on the map.</source>
        <translation>Ausstattung, Solaranlage und Preise der Häuser. Leere Felder für Peak-Leistung oder Preise bedeuten Standardwert aus den Berechnungseinstellungen. Dachneigung und Ausrichtung bestimmen den Ertragsfaktor, mit dem die Erzeugung skaliert wird. Strom, der an die Nachbarschaft verkauft wird, wird immer mit dem globalen Nachbarschaftspreis bezahlt. Ob ein Haus am Netz teilnimmt, legen Sie per Klick auf der Karte fest.</translation>
    </message>
    <message>
        <source>Load…</source>
        <translation>Laden …</translation>
    </message>
    <message>
        <source>Save…</source>
        <translation>Speichern …</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>Übernehmen</translation>
    </message>
    <message>
        <source>Load the settings from a settings file (JSON) and apply them (Ctrl+O)</source>
        <translation>Einstellungen aus einer Einstellungsdatei (JSON) laden und übernehmen (Strg+O)</translation>
    </message>
    <message>
        <source>Apply the changes and save all settings to a settings file (JSON) (Ctrl+S)</source>
        <translation>Änderungen übernehmen und alle Einstellungen in einer Einstellungsdatei (JSON) speichern (Strg+S)</translation>
    </message>
    <message>
        <source>Apply all changes and recalculate the simulation</source>
        <translation>Alle Änderungen übernehmen und die Simulation neu berechnen</translation>
    </message>
</context>
<context>
    <name>NEnergy::SummaryPanel</name>
    <message>
        <source>Current</source>
        <translation>Aktuell</translation>
    </message>
    <message>
        <source>Accumulated</source>
        <translation>Kumuliert</translation>
    </message>
    <message>
        <source>NEIGHBORHOOD SUMMARY</source>
        <translation>NACHBARSCHAFT</translation>
    </message>
    <message>
        <source>Grid</source>
        <translation>Netz</translation>
    </message>
    <message>
        <source>Net Flow</source>
        <translation>Netto-Fluss</translation>
    </message>
    <message>
        <source>The grid represents all connected houses sharing power in the neighborhood energy network.</source>
        <translation>Das Netz umfasst alle angeschlossenen Häuser, die sich im Nachbarschafts-Stromnetz Energie teilen.</translation>
    </message>
    <message>
        <source>Current Generation</source>
        <translation>Aktuelle Erzeugung</translation>
    </message>
    <message>
        <source>Total Generation</source>
        <translation>Gesamte Erzeugung</translation>
    </message>
    <message>
        <source>Current Consumption</source>
        <translation>Aktueller Verbrauch</translation>
    </message>
    <message>
        <source>Total Consumption</source>
        <translation>Gesamter Verbrauch</translation>
    </message>
    <message>
        <source>No house is part of the grid yet. Click on houses on the map or use “Opt all in” to start the calculation.</source>
        <translation>Noch kein Haus ist im Netz. Klicken Sie auf Häuser in der Karte oder auf „Alle anmelden“, um die Berechnung zu starten.</translation>
    </message>
</context>
<context>
    <name>NEnergy::TimelineBar</name>
    <message>
        <source>Start or pause the simulation (Space)</source>
        <translation>Simulation starten oder anhalten (Leertaste)</translation>
    </message>
    <message>
        <source>Day of the year (Left/Right arrow keys)</source>
        <translation>Tag des Jahres (Pfeiltasten links/rechts)</translation>
    </message>
    <message>
        <source>Choose a day in the calendar</source>
        <translation>Tag im Kalender wählen</translation>
    </message>
    <message>
        <source>Pause the simulation (Space)</source>
        <translation>Simulation anhalten (Leertaste)</translation>
    </message>
    <message>
        <source>Start the simulation (Space)</source>
        <translation>Simulation starten (Leertaste)</translation>
    </message>
    <message>
        <source>Year</source>
        <translation>Jahr</translation>
    </message>
    <message>
        <source>Simulated year. The playback continues with the next year after December 31st.</source>
        <translation>Simuliertes Jahr. Nach dem 31. Dezember läuft die Wiedergabe im nächsten Jahr weiter.</translation>
    </message>
</context>
<context>
    <name>Orientation</name>
    <message>
        <source>North</source>
        <translation>Nord</translation>
    </message>
    <message>
        <source>North-east</source>
        <translation>Nordost</translation>
    </message>
    <message>
        <source>East</source>
        <translation>Ost</translation>
    </message>
    <message>
        <source>South-east</source>
        <translation>Südost</translation>
    </message>
    <message>
        <source>South</source>
        <translation>Süd</translation>
    </message>
    <message>
        <source>South-west</source>
        <translation>Südwest</translation>
    </message>
    <message>
        <source>West</source>
        <translation>West</translation>
    </message>
    <message>
        <source>North-west</source>
        <translation>Nordwest</translation>
    </message>
</context>
<context>
    <name>SettingsDocument</name>
    <message>
        <source>The file is not valid JSON (%1).</source>
        <translation>Die Datei enthält kein gültiges JSON (%1).</translation>
    </message>
    <message>
        <source>The file is not a settings file of NEnergy.</source>
        <translation>Die Datei ist keine Einstellungsdatei von NEnergy.</translation>
    </message>
    <message>
        <source>The file was written by a newer version of NEnergy.</source>
        <translation>Die Datei wurde von einer neueren Version von NEnergy geschrieben.</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>The house database could not be created (%1).</source>
        <translation>Die Haus-Datenbank konnte nicht angelegt werden (%1).</translation>
    </message>
</context>
</TS>