
#ifndef VERSION_H
#define VERSION_H

/**
 * Return the long version of the Git tag for the Application.
 * e.g. "1.7.0-10-g97b35f8".
 *
 * @return long version of the Git tag
 */
const char* versionAppGetFullVersion();

/**
 * Initialises the version number of the Git tag in the start of the RAM
 *
 * ORIGIN = 0x20000000
 */
void versionInitVersionNumber();

#endif