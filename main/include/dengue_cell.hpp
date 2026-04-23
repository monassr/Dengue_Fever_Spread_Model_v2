#ifndef DENGUE_CELL_HPP
#define DENGUE_CELL_HPP

#include <cadmium/modeling/celldevs/asymm/cell.hpp>
#include "dengue_state.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

using namespace cadmium::celldevs;

class DengueCell : public AsymmCell<DengueState,double> {
public:
  DengueCell(const std::string& id,
             const std::shared_ptr<const AsymmCellConfig<DengueState,double>>& config)
    : AsymmCell<DengueState,double>(id, config)
  {
    const auto& c = config->rawCellConfig;
    c.at("beta_hm").get_to(beta_hm_);
    c.at("beta_mh").get_to(beta_mh_);
    c.at("sigma").get_to(sigma_h_);
    c.at("gamma").get_to(gamma_h_);
    c.at("sigma_m").get_to(sigma_m_);
    c.at("mu_m").get_to(mu_m_);
    c.at("K").get_to(K_);
    c.at("green_index").get_to(green_index_);
    c.at("breeding_rate").get_to(breeding_rate_);
    const auto& fog = c.at("fogging");
    fog.at("active").get_to(fogging_active_);
    fog.at("efficacy").get_to(fogging_efficacy_);
    const auto& seas = c.at("seasonality");
    seas.at("amplitude").get_to(seas_amplitude_);
    seas.at("phase").get_to(seas_phase_);
  }

  // Seasonal multiplier on transmission
  double seasonal_factor(double day) const {
    constexpr double TWO_PI_OVER_365 = 2.0 * std::numbers::pi / 365.0;
    return 1.0 + seas_amplitude_ * std::cos(TWO_PI_OVER_365 * (day - seas_phase_));
  }

  DengueState localComputation(
    DengueState state,
    const std::unordered_map<std::string,NeighborData<DengueState,double>>& nb
  ) const override {

    // Neighborhood-weights
    double Im_eff = 0.0, Ih_eff = 0.0, Nh_eff = 0.0;
    for (auto const& [nid, nd] : nb) {
      double w = nd.vicinity;
      Im_eff += nd.state->I_m * w;
      Ih_eff += nd.state->I   * w;
      Nh_eff += (nd.state->S + nd.state->E + nd.state->I + nd.state->R) * w;
    }
    if (Nh_eff < 1.0) Nh_eff = 1.0;  

    // Seasonality factor on transmission rates. 
    double season = seasonal_factor(state.day);
    double beta_hm_t = beta_hm_ * season;
    double beta_mh_t = beta_mh_ * season;

  
    // new Human E 
    double newE_h = std::min(state.S,   beta_hm_t * state.S   * (Im_eff / Nh_eff));

    // E to I
    double newI_h = sigma_h_ * state.E; 

    // I to R
    double newR_h = gamma_h_ * state.I;   


    // new Mosquito E 
    double newE_m = std::min(state.S_m, beta_mh_t * state.S_m * (Ih_eff / Nh_eff));

    // E_m to I_m
    double newI_m = sigma_m_ * state.E_m; 

    // Mosquito recruitment and deaths
    double recruitment = breeding_rate_ * green_index_ * K_;
    double deathS_m = mu_m_ * state.S_m;
    double deathE_m = mu_m_ * state.E_m;
    double deathI_m = mu_m_ * state.I_m;

    // update compartements
    state.S -= newE_h;
    state.E += newE_h - newI_h;
    state.I += newI_h - newR_h;
    state.R += newR_h;

    state.S_m += recruitment - newE_m - deathS_m;
    state.E_m += newE_m - newI_m - deathE_m;
    state.I_m += newI_m - deathI_m;

    // introduce fogging effect if active
    if (fogging_active_) {
      double survive = 1.0 - fogging_efficacy_;
      state.S_m *= survive;
      state.E_m *= survive;
      state.I_m *= survive;
    }

   
    state.S_m = std::max(0.0, state.S_m);
    state.E_m = std::max(0.0, state.E_m);
    state.I_m = std::max(0.0, state.I_m);

    state.day += 1.0;
    return state;
  }

  double outputDelay(const DengueState&) const override {
    return 1.0;
  }

private:
  double beta_hm_;
  double beta_mh_;
  double sigma_h_;
  double gamma_h_;
  double sigma_m_;
  double mu_m_;
  double K_;
  double green_index_;
  double breeding_rate_;
  bool   fogging_active_;
  double fogging_efficacy_;
  double seas_amplitude_;
  double seas_phase_;
};

#endif // DENGUE_CELL_HPP
