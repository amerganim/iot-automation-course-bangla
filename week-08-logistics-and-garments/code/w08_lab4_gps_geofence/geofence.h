// A geofence is a circle on the map.
// We want to know: is the truck inside or outside the circle?
#pragma once
#include <math.h>

// Distance between two places on earth, in meters.
inline double distanceMeters(double lat1, double lon1, double lat2, double lon2) {
  const double R = 6371000.0;                    // radius of the earth
  const double toRad = 3.14159265358979 / 180.0;
  double dLat = (lat2 - lat1) * toRad;
  double dLon = (lon2 - lon1) * toRad;
  double a = sin(dLat / 2) * sin(dLat / 2) +
             cos(lat1 * toRad) * cos(lat2 * toRad) * sin(dLon / 2) * sin(dLon / 2);
  return 2 * R * atan2(sqrt(a), sqrt(1 - a));
}

class Geofence {
 public:
  double latitude, longitude;                    // the center
  double radius;                                 // meters
  double margin = 20;                            // GPS moves a little. This stops false events.
  bool inside = false;

  Geofence(double lat, double lon, double meters)
      : latitude(lat), longitude(lon), radius(meters) {}

  // Returns 1 = just came in, -1 = just went out, 0 = no change
  int update(double lat, double lon) {
    double distance = distanceMeters(latitude, longitude, lat, lon);
    if (!inside && distance < radius - margin) {
      inside = true;
      return 1;
    }
    if (inside && distance > radius + margin) {
      inside = false;
      return -1;
    }
    return 0;
  }
};
