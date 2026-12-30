# Astronomical Julian Date Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The Julian Date assigns a continuous day count to astronomical instants. The conventional integer boundary is noon, historically convenient for keeping a night’s observations under one number. Its epoch is noon on 1 January 4713 BCE in the proleptic Julian calendar. The Julian calendar and the Julian Date serve separate purposes.

Choose scale S=1000 or 100000. Compute the signed scaled integer as 2440587×S+S/2 + floor(U/(D/S)). Apply the sign to the entire magnitude. The next change lies on the grid D/S. To invert a scaled value subtract the scaled epoch first and multiply by D/S using wide intermediates. The decimal display always truncates towards the preceding grid point, even before zero.
